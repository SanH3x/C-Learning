// std::set: valores únicos e ordenados.

#include <iostream>
#include <set>

int main() {
    const std::set<int> ids = {5, 1, 3, 1, 3};  // duplicatas são ignoradas

    for (int id : ids) {
        std::cout << id << " ";
    }
    std::cout << "\n";  // saída: 1 3 5 (ordenado, sem duplicatas)

    if (ids.find(3) != ids.end()) {
        std::cout << "3 está presente\n";
    }
    return 0;
}
