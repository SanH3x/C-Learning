// Concorrência: processa pedidos em paralelo com std::async e coleta os resultados via std::future.

#include <future>
#include <iostream>
#include <vector>

int process_order(int id) { return id * 100; }

int main() {
    std::vector<std::future<int>> results;

    for (int id = 1; id <= 5; ++id) {
        results.push_back(std::async(std::launch::async, process_order, id));
    }

    for (auto& result : results) {
        std::cout << "Resultado: " << result.get() << "\n";  // get() bloqueia até concluir
    }
    return 0;
}
