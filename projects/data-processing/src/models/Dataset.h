#pragma once
#include <string>
#include <vector>

struct Dataset {
    int id = 0;
    std::string nome;
    std::string nomeArquivoOriginal;
    int quantidadeLinhas = 0;
    int quantidadeColunas = 0;
    std::vector<std::string> colunas;
    std::string criadoEm;
};
