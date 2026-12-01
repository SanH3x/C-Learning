// std::multimap: como o map, mas aceita várias entradas com a mesma chave.

#include <iostream>
#include <map>
#include <string>

int main() {
    std::multimap<std::string, std::string> courses_by_professor;
    courses_by_professor.insert({"Joao", "Cálculo I"});
    courses_by_professor.insert({"Joao", "Cálculo II"});
    courses_by_professor.insert({"Maria", "Programação"});

    const auto range = courses_by_professor.equal_range("Joao");
    for (auto it = range.first; it != range.second; ++it) {
        std::cout << it->second << "\n";
    }
    return 0;  // saída: Cálculo I, Cálculo II
}
