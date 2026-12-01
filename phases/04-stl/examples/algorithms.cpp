// Algoritmos funcionam com qualquer container, operando de forma genérica sobre iteradores.

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> data = {5, 2, 8, 1, 9, 3};

    std::sort(data.begin(), data.end());                                  // ordena
    const bool exists = std::binary_search(data.begin(), data.end(), 8);  // O(log n), exige ordem
    const auto max_it = std::max_element(data.begin(), data.end());       // iterador para o maior
    const int sum = std::accumulate(data.begin(), data.end(), 0);         // soma tudo
    const auto greater_than_5 =
        std::count_if(data.begin(), data.end(), [](int v) { return v > 5; });

    std::cout << "8 existe? " << (exists ? "sim" : "não") << "\n";
    std::cout << "Maior: " << *max_it << "\n";
    std::cout << "Soma: " << sum << "\n";
    std::cout << "Maiores que 5: " << greater_than_5 << "\n";
    return 0;
}
