// Mini-projeto da fase: relatório de vendas com algoritmos e containers da STL.

#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> sales = {120, 85, 200, 150, 90};

    // Soma total com accumulate
    const int total = std::accumulate(sales.begin(), sales.end(), 0);

    // Ordenar decrescente
    std::sort(sales.begin(), sales.end(), std::greater<int>());

    // Transformar (aplicar imposto de 10%)
    std::vector<double> with_tax(sales.size());
    std::transform(sales.begin(), sales.end(), with_tax.begin(),
                   [](int value) { return value * 1.10; });

    // Vendas por categoria com unordered_map
    const std::unordered_map<std::string, int> sales_by_category = {
        {"Eletrônicos", 500}, {"Livros", 200}, {"Roupas", 350}};

    std::cout << "Total: " << total << "\n";

    std::cout << "Vendas (decrescente, com imposto de 10%):\n";
    for (std::size_t i = 0; i < sales.size(); ++i) {
        std::cout << "  " << sales[i] << " -> " << with_tax[i] << "\n";
    }

    std::cout << "Por categoria:\n";
    for (const auto& [category, value] : sales_by_category) {
        std::cout << "  " << category << ": " << value << "\n";
    }
    return 0;
}
