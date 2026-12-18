#pragma once
#include <cstdlib>
#include <fstream>
#include <string>

namespace config {

// Procura a string de conexao, nesta ordem:
//   1) variavel de ambiente DATABASE_URL
//   2) arquivo .env na pasta atual (linha DATABASE_URL=...)
//   3) padrao de desenvolvimento local
// O valor e calculado uma vez so e reaproveitado nas proximas conexoes.
inline std::string connectionString()
{
    static const std::string valor = [] {
        if (const char* env = std::getenv("DATABASE_URL"))
            return std::string(env);

        std::ifstream arquivo(".env");
        const std::string chave = "DATABASE_URL=";
        std::string linha;

        while (std::getline(arquivo, linha))
        {
            if (linha.compare(0, 3, "\xEF\xBB\xBF") == 0) linha.erase(0, 3); // BOM do Notepad
            if (!linha.empty() && linha.back() == '\r') linha.pop_back();     // CRLF

            if (linha.rfind(chave, 0) != 0) continue;

            std::string conteudo = linha.substr(chave.size());
            if (conteudo.size() >= 2 && conteudo.front() == '"' && conteudo.back() == '"')
                conteudo = conteudo.substr(1, conteudo.size() - 2);
            return conteudo;
        }

        return std::string("host=localhost port=5432 dbname=data_processing "
                           "user=postgres password=postgres");
    }();

    return valor;
}

} // namespace config
