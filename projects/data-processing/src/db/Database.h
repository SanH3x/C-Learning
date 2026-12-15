#pragma once
#include <pqxx/pqxx>
#include "../config/Config.h"

namespace db {

// Cria uma nova conexao a cada chamada. Simples e thread-safe (cada
// thread tem sua propria conexao), ao custo de nao reaproveitar
// conexoes existentes. Para um servico de alto volume, trocar por um
// pool de conexoes (ex.: um conjunto fixo de conexoes reutilizadas).
inline pqxx::connection conectar()
{
    return pqxx::connection(config::connectionString());
}

} // namespace db
