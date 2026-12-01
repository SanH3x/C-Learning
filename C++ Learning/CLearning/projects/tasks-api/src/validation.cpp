#include "tasks/validation.hpp"

#include <utility>

#include "tasks/text_utils.hpp"

namespace tasks {

ParsedPatch parse_patch(const crow::json::rvalue& body) {
    ParsedPatch out;
    if (body.t() != crow::json::type::Object) {
        out.error = "O corpo deve ser um objeto JSON";
        return out;
    }

    if (body.has("title")) {
        if (body["title"].t() != crow::json::type::String) {
            out.error = "'title' deve ser uma string";
            return out;
        }
        std::string title = trim(body["title"].s());
        if (title.empty() || title.size() > kMaxTitle) {
            out.error = "'title' deve ter entre 1 e " + std::to_string(kMaxTitle) + " caracteres";
            return out;
        }
        out.patch.title = std::move(title);
    }

    if (body.has("description")) {
        if (body["description"].t() != crow::json::type::String) {
            out.error = "'description' deve ser uma string";
            return out;
        }
        std::string description = body["description"].s();
        if (description.size() > kMaxDescription) {
            out.error = "'description' excede " + std::to_string(kMaxDescription) + " caracteres";
            return out;
        }
        out.patch.description = std::move(description);
    }

    if (body.has("done")) {
        const auto type = body["done"].t();
        if (type != crow::json::type::True && type != crow::json::type::False) {
            out.error = "'done' deve ser booleano";
            return out;
        }
        out.patch.done = (type == crow::json::type::True);
    }
    return out;
}

}  // namespace tasks
