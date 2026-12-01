// std::unordered_map: ideal para contagem, cache e lookup rápido (tabela hash).

#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>

int main() {
    std::istringstream text("a b a c b a");
    std::unordered_map<std::string, int> count;

    std::string word;
    while (text >> word) {
        ++count[word];
    }

    for (const auto& [w, n] : count) {
        std::cout << w << ": " << n << "\n";
    }
    // a: 3, b: 2, c: 1 (ordem não garantida)
    return 0;
}
