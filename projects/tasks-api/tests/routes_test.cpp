// Testes de ponta a ponta das rotas: as requisições passam pelo roteador do Crow
// (handle_full), sem abrir socket e usando um SQLite em memória.

#include "tasks/routes.hpp"

#include <gtest/gtest.h>

#include <string>

#include "tasks/database.hpp"

namespace {

class ApiTest : public ::testing::Test {
protected:
    ApiTest() : db_(":memory:") {
        tasks::register_routes(app_, db_);
        app_.validate();
    }

    crow::response call(crow::HTTPMethod method, const std::string& target,
                        const std::string& body = "") {
        crow::request req;
        req.method = method;
        req.raw_url = target;
        req.url = target.substr(0, target.find('?'));
        req.url_params = crow::query_string(target);
        req.body = body;

        crow::response res;
        app_.handle_full(req, res);
        return res;
    }

    static crow::json::rvalue json(const crow::response& res) { return crow::json::load(res.body); }

    long long create(const std::string& title) {
        const auto res = call(crow::HTTPMethod::POST, "/tasks", R"({"title":")" + title + R"("})");
        return json(res)["id"].i();
    }

    tasks::Database db_;
    crow::SimpleApp app_;
};

}  // namespace

using crow::HTTPMethod;

TEST_F(ApiTest, HealthCheck) {
    const auto res = call(HTTPMethod::GET, "/health");
    EXPECT_EQ(res.code, 200);
    EXPECT_EQ(json(res)["status"].s(), "ok");
}

TEST_F(ApiTest, CreateReturns201WithLocationHeader) {
    auto res = call(HTTPMethod::POST, "/tasks", R"({"title":"Estudar","description":"Fase 6"})");

    EXPECT_EQ(res.code, 201);
    EXPECT_EQ(res.get_header_value("Location"), "/tasks/1");
    const auto body = json(res);
    EXPECT_EQ(body["title"].s(), "Estudar");
    EXPECT_EQ(body["done"].b(), false);
}

TEST_F(ApiTest, CreateRequiresTitle) {
    const auto res = call(HTTPMethod::POST, "/tasks", R"({"description":"sem título"})");
    EXPECT_EQ(res.code, 400);
    EXPECT_TRUE(json(res).has("error"));
}

TEST_F(ApiTest, CreateRejectsInvalidJson) {
    EXPECT_EQ(call(HTTPMethod::POST, "/tasks", "{nao e json").code, 400);
}

TEST_F(ApiTest, GetReturnsTaskOr404) {
    const auto id = create("A");
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks/" + std::to_string(id)).code, 200);
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks/999").code, 404);
}

TEST_F(ApiTest, ListSupportsFilterAndPagination) {
    create("a");
    create("b");
    create("c");
    call(HTTPMethod::PATCH, "/tasks/2", R"({"done":true})");

    const auto all = json(call(HTTPMethod::GET, "/tasks"));
    EXPECT_EQ(all["count"].i(), 3);

    const auto done = json(call(HTTPMethod::GET, "/tasks?done=true"));
    EXPECT_EQ(done["count"].i(), 1);
    EXPECT_EQ(done["items"][0]["title"].s(), "b");

    const auto page = json(call(HTTPMethod::GET, "/tasks?limit=1&offset=2"));
    EXPECT_EQ(page["count"].i(), 1);
    EXPECT_EQ(page["items"][0]["title"].s(), "c");
}

TEST_F(ApiTest, ListRejectsInvalidQueryParameters) {
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks?done=talvez").code, 400);
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks?limit=0").code, 400);
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks?limit=201").code, 400);
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks?limit=abc").code, 400);
    EXPECT_EQ(call(HTTPMethod::GET, "/tasks?offset=-1").code, 400);
}

TEST_F(ApiTest, PatchUpdatesOnlyGivenFields) {
    const auto id = std::to_string(create("original"));
    const auto res = call(HTTPMethod::PATCH, "/tasks/" + id, R"({"done":true})");

    EXPECT_EQ(res.code, 200);
    EXPECT_EQ(json(res)["title"].s(), "original");
    EXPECT_EQ(json(res)["done"].b(), true);
}

TEST_F(ApiTest, PatchWithoutFieldsIsRejected) {
    const auto id = std::to_string(create("x"));
    EXPECT_EQ(call(HTTPMethod::PATCH, "/tasks/" + id, "{}").code, 400);
}

TEST_F(ApiTest, PutReplacesAndResetsOmittedFields) {
    const auto id = std::to_string(create("antigo"));
    call(HTTPMethod::PATCH, "/tasks/" + id, R"({"description":"x","done":true})");

    const auto res = call(HTTPMethod::PUT, "/tasks/" + id, R"({"title":"novo"})");
    EXPECT_EQ(res.code, 200);
    EXPECT_EQ(json(res)["title"].s(), "novo");
    EXPECT_EQ(json(res)["description"].s(), "");
    EXPECT_EQ(json(res)["done"].b(), false);
}

TEST_F(ApiTest, PutRequiresTitle) {
    const auto id = std::to_string(create("x"));
    EXPECT_EQ(call(HTTPMethod::PUT, "/tasks/" + id, R"({"done":true})").code, 400);
}

TEST_F(ApiTest, UpdateOfMissingTaskReturns404) {
    EXPECT_EQ(call(HTTPMethod::PATCH, "/tasks/999", R"({"done":true})").code, 404);
}

TEST_F(ApiTest, DeleteReturns204ThenSubsequent404) {
    const auto id = std::to_string(create("x"));
    EXPECT_EQ(call(HTTPMethod::DELETE, "/tasks/" + id).code, 204);
    EXPECT_EQ(call(HTTPMethod::DELETE, "/tasks/" + id).code, 404);
}

TEST_F(ApiTest, InvalidIdIsRejected) { EXPECT_EQ(call(HTTPMethod::GET, "/tasks/0").code, 400); }

TEST_F(ApiTest, UnknownRouteReturnsJson404) {
    const auto res = call(HTTPMethod::GET, "/nao-existe");
    EXPECT_EQ(res.code, 404);
    EXPECT_TRUE(json(res).has("error"));
}
