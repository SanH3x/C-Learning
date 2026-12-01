// std::vector: array dinâmico.

#include <iostream>
#include <vector>

int main() {
    std::vector<int> grades = {8, 7, 9};
    grades.push_back(10);              // adiciona no final
    grades.insert(grades.begin(), 6);  // insere no início: O(n), custoso

    for (int g : grades) {
        std::cout << g << " ";
    }
    std::cout << "\n";  // saída: 6 8 7 9 10

    std::cout << "Tamanho: " << grades.size() << "\n";
    return 0;
}
