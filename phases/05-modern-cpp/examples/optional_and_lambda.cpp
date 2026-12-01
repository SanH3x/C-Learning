// C++ moderno: std::optional para ausência de valor e lambdas com captura em algoritmos.

#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

// std::nullopt indica "sem valor", sem recorrer a exceções ou valores mágicos.
std::optional<double> apply_discount(double price, double percent) {
    if (percent < 0 || percent > 100) {
        return std::nullopt;
    }
    return price * (1 - percent / 100);
}

int main() {
    if (const auto result = apply_discount(100.0, 15.0)) {
        std::cout << "Preço com desconto: " << *result << "\n";
    } else {
        std::cout << "Percentual inválido\n";
    }

    if (!apply_discount(100.0, 150.0)) {
        std::cout << "150% é rejeitado: percentual inválido\n";
    }

    // Lambda com captura usada em algoritmo
    const std::vector<int> prices = {50, 200, 75, 300, 120};
    const int limit = 100;
    const auto above_limit =
        std::count_if(prices.begin(), prices.end(), [limit](int p) { return p > limit; });

    std::cout << "Preços acima de " << limit << ": " << above_limit << "\n";
    return 0;
}
