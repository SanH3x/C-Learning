#pragma once
#include <sstream>
#include <string>
#include <vector>

namespace sql {

// Divide um script SQL em comandos (separados por ';'), descartando
// linhas de comentario ("-- ...") e trechos vazios.
// Limitacao: nao trata ';' dentro de texto entre aspas nem de comentarios.
inline std::vector<std::string> dividirComandos(const std::string& script)
{
    std::vector<std::string> comandos;
    std::stringstream partes(script);
    std::string parte;

    while (std::getline(partes, parte, ';'))
    {
        std::stringstream linhas(parte);
        std::string linha, limpo;

        while (std::getline(linhas, linha))
        {
            auto inicio = linha.find_first_not_of(" \t\r");
            if (inicio == std::string::npos) continue;
            if (linha.compare(inicio, 2, "--") == 0) continue;
            limpo += linha + "\n";
        }

        if (!limpo.empty())
            comandos.push_back(limpo);
    }

    return comandos;
}

} // namespace sql
