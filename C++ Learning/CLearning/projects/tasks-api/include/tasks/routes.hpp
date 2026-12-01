#pragma once

#include <crow.h>

#include "tasks/database.hpp"

namespace tasks {

// Registra todas as rotas da API em `app`. `db` deve sobreviver ao app.
void register_routes(crow::SimpleApp& app, Database& db);

}  // namespace tasks
