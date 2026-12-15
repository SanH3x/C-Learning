#pragma once
#include <string>
#include <cstdlib>

namespace config {

// Le a string de conexao da variavel de ambiente DATABASE_URL.
// Sem ela, usa um padrao de desenvolvimento local -- ajuste
// usuario/senha/banco conforme o seu PostgreSQL.
inline std::string connectionString()
{
    if (const char* env = std::getenv("DATABASE_URL"))
        return std::string(env);

    return "host=localhost port=5432 dbname=data_processing "
           "user=postgres password=postgres";
}

} // namespace config
