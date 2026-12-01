// std::forward_list: lista simplesmente encadeada; usada quando não é preciso voltar
// aos elementos anteriores (menor consumo de memória).

#include <forward_list>
#include <iostream>

int main() {
    std::forward_list<int> numbers = {3, 1, 2};
    numbers.push_front(0);
    numbers.sort();

    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << "\n";  // saída: 0 1 2 3
    return 0;
}
