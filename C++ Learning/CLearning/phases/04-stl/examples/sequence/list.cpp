// std::list: lista duplamente encadeada.

#include <iostream>
#include <iterator>
#include <list>
#include <string>

int main() {
    std::list<std::string> queue = {"Ana", "Bruno", "Carlos"};

    auto it = queue.begin();
    std::advance(it, 1);              // move o iterador até "Bruno"
    queue.insert(it, "Prioritário");  // O(1), sem deslocar elementos

    for (const auto& name : queue) {
        std::cout << name << " ";
    }
    std::cout << "\n";  // saída: Ana Prioritário Bruno Carlos
    return 0;
}
