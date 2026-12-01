// Polimorfismo (interface abstrata) e templates de função.
// As conexões são simuladas: apenas imprimem a query que executariam.

#include <algorithm>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Connection {
public:
    virtual ~Connection() = default;
    virtual void execute(const std::string& query) = 0;
};

class PostgresConnection : public Connection {
public:
    void execute(const std::string& query) override { std::cout << "[Postgres] " << query << "\n"; }
};

class SqliteConnection : public Connection {
public:
    void execute(const std::string& query) override { std::cout << "[SQLite] " << query << "\n"; }
};

// Template genérico: retorna std::nullopt para vetor vazio (em vez de comportamento indefinido).
template <typename T>
std::optional<T> max_value(const std::vector<T>& values) {
    if (values.empty()) {
        return std::nullopt;
    }
    return *std::max_element(values.begin(), values.end());
}

int main() {
    std::vector<std::unique_ptr<Connection>> connections;
    connections.push_back(std::make_unique<PostgresConnection>());
    connections.push_back(std::make_unique<SqliteConnection>());

    for (auto& connection : connections) {
        connection->execute("SELECT * FROM users");
    }

    const std::vector<int> grades = {7, 9, 5, 10, 8};
    std::cout << "Maior nota: " << max_value(grades).value() << "\n";

    const std::vector<std::string> names = {"Ana", "Carlos", "Bruno"};
    std::cout << "Maior nome (ordem alfabética): " << max_value(names).value() << "\n";

    const std::vector<int> empty;
    std::cout << "Vetor vazio tem máximo? " << std::boolalpha << max_value(empty).has_value()
              << "\n";
    return 0;
}
