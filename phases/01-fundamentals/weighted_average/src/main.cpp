// Compilar da pasta weighted_average com g++ -std=c++17 src/main.cpp src/weighted_average.cpp -o
// weighted_average.exe

// Calculadora de média ponderada interativa (CLI).

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "weighted_average.hpp"

namespace {

// Lê uma linha e converte para double. Aceita vírgula ou ponto decimal.
// Repete até receber um valor válido que satisfaça `valid`; retorna false em EOF.
template <typename Predicate>
bool prompt_number(const std::string& label, double& out, Predicate valid,
                   const std::string& error_message) {
    std::string line;
    while (std::cout << label, std::getline(std::cin, line)) {
        std::replace(line.begin(), line.end(), ',', '.');
        try {
            std::size_t consumed = 0;
            const double value = std::stod(line, &consumed);
            if (consumed == line.size() && valid(value)) {
                out = value;
                return true;
            }
        } catch (const std::exception&) {
            // cai na mensagem de erro abaixo
        }
        std::cout << error_message << "\n";
    }
    return false;
}

}  // namespace

int main() {
    std::cout << "=========================================\n"
              << " CALCULADORA DE MÉDIA PONDERADA\n"
              << "=========================================\n\n";

    double count = 0.0;
    if (!prompt_number(
            "Quantidade de avaliações: ", count,
            [](double v) { return v >= 1.0 && v == static_cast<int>(v); },
            "Digite um número inteiro maior que zero.")) {
        return 1;
    }

    std::vector<fundamentals::Assessment> assessments;
    for (int i = 1; i <= static_cast<int>(count); ++i) {
        fundamentals::Assessment a;
        std::cout << "\nAvaliação " << i << "\nNome: ";
        if (!std::getline(std::cin, a.name)) {
            return 1;
        }
        if (!prompt_number(
                "Nota: ", a.grade, [](double) { return true; }, "Nota inválida.") ||
            !prompt_number(
                "Peso: ", a.weight, [](double v) { return v >= 0.0; },
                "O peso deve ser um número maior ou igual a zero.")) {
            return 1;
        }
        assessments.push_back(std::move(a));
    }

    const auto average = fundamentals::weighted_average(assessments);
    if (!average) {
        std::cout << "\nErro: a soma dos pesos deve ser maior que zero.\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(2)
              << "\n=========================================\nRESUMO\n"
              << "=========================================\n";
    for (const auto& a : assessments) {
        std::cout << "Nome : " << a.name << "\nNota : " << a.grade << "\nPeso : " << a.weight
                  << "\n-------------------------\n";
    }
    std::cout << "Soma dos pesos: " << fundamentals::total_weight(assessments)
              << "\nMédia ponderada: " << *average << "\n";
    return 0;
}
