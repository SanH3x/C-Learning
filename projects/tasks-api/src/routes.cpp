#include "tasks/routes.hpp"

#include <exception>
#include <string>
#include <string_view>
#include <utility>

#include "tasks/text_utils.hpp"
#include "tasks/validation.hpp"

namespace tasks {

namespace {

// ---------- helpers de resposta ----------

crow::response json_response(int code, const crow::json::wvalue& body) {
    crow::response res(code, body.dump());
    res.set_header("Content-Type", "application/json");
    return res;
}

crow::response json_error(int code, const std::string& message) {
    crow::json::wvalue body;
    body["error"] = message;
    return json_response(code, body);
}

crow::json::wvalue to_json(const Task& t) {
    crow::json::wvalue w;
    w["id"] = t.id;
    w["title"] = t.title;
    w["description"] = t.description;
    w["done"] = t.done;
    w["created_at"] = t.created_at;
    return w;
}

// Converte exceções inesperadas (ex.: falha do SQLite) em 500 com corpo JSON.
template <typename Handler>
crow::response guarded(Handler&& handler) {
    try {
        return handler();
    } catch (const std::exception& e) {
        CROW_LOG_ERROR << "Erro interno: " << e.what();
        return json_error(500, "Erro interno do servidor");
    }
}

// Lê um parâmetro inteiro da query string; usa `fallback` se ausente. nullopt se inválido.
std::optional<int> int_param(const crow::request& req, const char* name, int fallback) {
    const char* raw = req.url_params.get(name);
    if (!raw) {
        return fallback;
    }
    return parse_int(raw);
}

// ---------- handlers ----------

crow::response handle_collection(Database& db, const crow::request& req) {
    if (req.method == "POST"_method) {
        const auto body = crow::json::load(req.body);
        if (!body) {
            return json_error(400, "JSON inválido");
        }

        const auto parsed = parse_patch(body);
        if (!parsed.error.empty()) {
            return json_error(400, parsed.error);
        }
        if (!parsed.patch.title) {
            return json_error(400, "'title' é obrigatório");
        }

        const Task created = db.create(*parsed.patch.title, parsed.patch.description.value_or(""),
                                       parsed.patch.done.value_or(false));

        auto res = json_response(201, to_json(created));
        res.set_header("Location", "/tasks/" + std::to_string(created.id));
        return res;
    }

    // GET: filtros e paginação via query string
    std::optional<bool> done;
    if (const char* d = req.url_params.get("done")) {
        const std::string_view v(d);
        if (v == "true" || v == "1") {
            done = true;
        } else if (v == "false" || v == "0") {
            done = false;
        } else {
            return json_error(400, "'done' deve ser true ou false");
        }
    }

    const auto limit = int_param(req, "limit", 50);
    const auto offset = int_param(req, "offset", 0);
    if (!limit || *limit < 1 || *limit > 200) {
        return json_error(400, "'limit' deve estar entre 1 e 200");
    }
    if (!offset || *offset < 0) {
        return json_error(400, "'offset' deve ser >= 0");
    }

    crow::json::wvalue::list items;
    for (const auto& t : db.list(done, *limit, *offset)) {
        items.push_back(to_json(t));
    }

    crow::json::wvalue body;
    body["count"] = items.size();
    body["items"] = std::move(items);
    return json_response(200, body);
}

crow::response handle_item(Database& db, const crow::request& req, int id) {
    if (id < 1) {
        return json_error(400, "ID inválido");
    }

    if (req.method == "GET"_method) {
        const auto task = db.get(id);
        if (!task) {
            return json_error(404, "Tarefa não encontrada");
        }
        return json_response(200, to_json(*task));
    }

    if (req.method == "DELETE"_method) {
        if (!db.remove(id)) {
            return json_error(404, "Tarefa não encontrada");
        }
        return crow::response(204);
    }

    // PUT / PATCH
    const auto body = crow::json::load(req.body);
    if (!body) {
        return json_error(400, "JSON inválido");
    }

    const auto parsed = parse_patch(body);
    if (!parsed.error.empty()) {
        return json_error(400, parsed.error);
    }

    TaskPatch patch = parsed.patch;
    if (req.method == "PUT"_method) {
        // PUT = substituição completa: 'title' obrigatório e
        // campos omitidos voltam ao valor padrão.
        if (!patch.title) {
            return json_error(400, "'title' é obrigatório no PUT");
        }
        if (!patch.description) {
            patch.description = "";
        }
        if (!patch.done) {
            patch.done = false;
        }
    } else if (!patch.title && !patch.description && !patch.done) {
        return json_error(400, "Informe ao menos um campo para atualizar");
    }

    const auto updated = db.update(id, patch);
    if (!updated) {
        return json_error(404, "Tarefa não encontrada");
    }
    return json_response(200, to_json(*updated));
}

}  // namespace

void register_routes(crow::SimpleApp& app, Database& db) {
    CROW_ROUTE(app, "/health")([] {
        crow::json::wvalue body;
        body["status"] = "ok";
        return json_response(200, body);
    });

    // O Crow trata todos os métodos de um caminho num único handler (req.method).
    CROW_ROUTE(app, "/tasks")
        .methods("GET"_method, "POST"_method)([&db](const crow::request& req) -> crow::response {
            return guarded([&]() -> crow::response { return handle_collection(db, req); });
        });

    CROW_ROUTE(app, "/tasks/<int>")
        .methods("GET"_method, "PUT"_method, "PATCH"_method,
                 "DELETE"_method)([&db](const crow::request& req, int id) -> crow::response {
            return guarded([&]() -> crow::response { return handle_item(db, req, id); });
        });

    // 404 em JSON para rotas inexistentes
    CROW_CATCHALL_ROUTE(app)
    ([](const crow::request&) { return json_error(404, "Rota não encontrada"); });
}

}  // namespace tasks
