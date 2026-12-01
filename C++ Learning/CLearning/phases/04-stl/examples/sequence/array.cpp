// std::array: array de tamanho fixo.

#include <array>
#include <iostream>

int main() {
    const std::array<int, 5> grades = {8, 7, 9, 6, 10};

    std::cout << "Elemento 2: " << grades[2] << "\n";
    std::cout << "Tamanho fixo: " << grades.size() << "\n";
    // grades.push_back(1);  // ERRO de compilação: array não cresce
    return 0;
}
