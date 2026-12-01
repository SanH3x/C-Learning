// Sobrecarga de funções: média de 2 ou 3 notas de um aluno.

#include <iostream>
#include <string>

double average(double a, double b) { return (a + b) / 2.0; }

double average(double a, double b, double c) { return (a + b + c) / 3.0; }

int main() {
    const std::string name = "Heitor";
    const double grade1 = 5.5;
    const double grade2 = 7.5;
    const double grade3 = 9.0;

    std::cout << "Aluno: " << name << "\n";
    std::cout << "Média (2 notas): " << average(grade1, grade2) << "\n";
    std::cout << "Média (3 notas): " << average(grade1, grade2, grade3) << "\n";
    return 0;
}
