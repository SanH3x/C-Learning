#pragma once

#include <optional>
#include <string>
#include <vector>

namespace fundamentals {

struct Assessment {
    std::string name;
    double grade = 0.0;
    double weight = 0.0;
};

// Soma dos pesos de todas as avaliações.
double total_weight(const std::vector<Assessment>& assessments);

// Média ponderada: sum(nota * peso) / sum(peso).
// Retorna std::nullopt se a lista for vazia, se houver peso negativo
// ou se a soma dos pesos não for positiva.
std::optional<double> weighted_average(const std::vector<Assessment>& assessments);

}  // namespace fundamentals
