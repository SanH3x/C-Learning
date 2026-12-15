#pragma once
#include <string>

struct EstatisticaColuna {
    std::string coluna;
    int quantidade = 0;
    double media = 0.0;
    double mediana = 0.0;
    double desvioPadrao = 0.0;
    double minimo = 0.0;
    double maximo = 0.0;
    double q1 = 0.0;
    double q3 = 0.0;
};
