#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <pqxx/pqxx>
#include "Database.h"
#include "SqlScript.h"

namespace db {

// Aplica sql/schema.sql ao iniciar o servidor. Os comandos usam
// IF NOT EXISTS, entao repetir a cada inicializacao e seguro.
// Retorna false se nao conseguir conectar ou aplicar o schema.
// O banco em si (CREATE DATABASE data_processing) continua sendo criado uma vez, a mao.
inline bool aplicarSchema(const std::string& caminho = "sql/schema.sql")
{
    std::ifstream arquivo(caminho);
    if (!arquivo.is_open())
    {
        std::cerr << "[schema] Aviso: '" << caminho << "' nao encontrado "
                     "(rode o .exe a partir da pasta do projeto). "
                     "Seguindo sem aplicar o schema.\n";
        return true;
    }

    std::stringstream conteudo;
    conteudo << arquivo.rdbuf();

    try {
        auto conexao = conectar();
        pqxx::work txn(conexao);

        int aplicados = 0;
        for (const auto& comando : sql::dividirComandos(conteudo.str()))
        {
            txn.exec(comando);
            ++aplicados;
        }

        txn.commit();
        std::cout << "[schema] " << aplicados << " comandos aplicados.\n";
        return true;
    } catch (const std::exception& e) {
        std::cerr << "[schema] Falha ao conectar ou aplicar o schema: " << e.what() << "\n";
        return false;
    }
}

} // namespace db
