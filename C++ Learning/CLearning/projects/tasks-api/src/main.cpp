#include <crow.h>

#include <exception>
#include <iostream>

#include "tasks/config.hpp"
#include "tasks/database.hpp"
#include "tasks/routes.hpp"

int main() {
    try {
        const auto config = tasks::load_config();

        tasks::Database db(config.db_path);
        crow::SimpleApp app;
        tasks::register_routes(app, db);

        CROW_LOG_INFO << "Banco: " << config.db_path;
        app.bindaddr(config.host).port(config.port).multithreaded().run();
    } catch (const std::exception& e) {
        std::cerr << "Erro fatal: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
