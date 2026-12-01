// std::map: pares chave-valor com chaves únicas, ordenados pela chave.

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> stock;
    stock["Teclado"] = 15;
    stock["Mouse"] = 30;
    stock["Monitor"] = 8;

    for (const auto& [product, quantity] : stock) {
        std::cout << product << ": " << quantity << "\n";
    }
    // saída ordenada alfabeticamente pela chave
    return 0;
}
