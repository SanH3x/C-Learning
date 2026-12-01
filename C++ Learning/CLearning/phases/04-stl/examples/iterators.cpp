// Iteradores: a ponte entre containers e algoritmos; percorrem qualquer estrutura interna.

#include <iostream>
#include <vector>

int main() {
    const std::vector<int> numbers = {10, 20, 30};

    // Iterador explícito
    for (std::vector<int>::const_iterator it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // Mesma coisa com auto (C++11)
    for (auto it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // Range-based for: o mais usado no dia a dia, esconde o iterador
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << "\n";
    return 0;
}
