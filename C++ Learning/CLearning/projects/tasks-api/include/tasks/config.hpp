#pragma once

#include <cstdint>
#include <functional>
#include <string>

namespace tasks {

struct Config {
    std::string db_path = "tasks.db";
    std::string host = "0.0.0.0";
    std::uint16_t port = 8080;
};

// Função de consulta de variáveis de ambiente (injetável para facilitar testes).
using EnvLookup = std::function<const char*(const char*)>;

// Lê DB_PATH, HOST e PORT. Variáveis ausentes ou vazias usam o valor padrão.
// Lança std::invalid_argument se PORT não for um inteiro entre 1 e 65535.
Config load_config(const EnvLookup& lookup);
Config load_config();  // usa std::getenv

}  // namespace tasks
