// std::unordered_multimap: várias entradas por chave, sem ordem; útil para agrupamento rápido.

#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_multimap<std::string, int> sales_by_day;
    sales_by_day.insert({"Segunda", 100});
    sales_by_day.insert({"Segunda", 150});
    sales_by_day.insert({"Terça", 80});

    const auto range = sales_by_day.equal_range("Segunda");
    for (auto it = range.first; it != range.second; ++it) {
        std::cout << it->second << " ";
    }
    std::cout << "\n";  // 100 150 (ordem entre eles não garantida)
    return 0;
}
