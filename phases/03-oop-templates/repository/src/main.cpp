// Mesmo código cliente trabalhando com dois repositórios por trás da mesma interface.
// Uso: p03_repository [arquivo]   (padrão: people.txt no diretório atual)

#include <iostream>
#include <memory>
#include <string>

#include "repository/file_repository.hpp"
#include "repository/in_memory_repository.hpp"
#include "repository/person.hpp"

namespace {

void demo(const std::string& title, repo::Repository<repo::Person>& repository) {
    repository.clear();
    repository.save({1, "Joao"});
    repository.save({2, "Maria"});
    repository.save({3, "Pedro"});

    std::cout << "=== " << title << " ===\n";
    for (const auto& person : repository.list()) {
        std::cout << person.id() << " " << person.name() << "\n";
    }
    std::cout << "\n";
}

}  // namespace

int main(int argc, char** argv) {
    const std::string path = argc > 1 ? argv[1] : "people.txt";

    try {
        auto memory = std::make_unique<repo::InMemoryRepository<repo::Person>>();
        demo("Memória", *memory);

        repo::FileRepository<repo::Person> file(path);
        demo("Arquivo (" + path + ")", file);
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
