// std::multiset: valores ordenados, com duplicatas permitidas.

#include <iostream>
#include <set>

int main() {
    const std::multiset<int> grades = {7, 8, 7, 9, 8, 7};

    std::cout << "Quantidade de 7s: " << grades.count(7) << "\n";  // 3

    for (int g : grades) {
        std::cout << g << " ";
    }
    std::cout << "\n";  // saída: 7 7 7 8 8 9
    return 0;
}
