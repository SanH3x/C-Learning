#pragma once

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "repository/repository.hpp"

namespace repo {

// Persiste uma entidade por linha em um arquivo texto.
// Requisitos de T: construtível por padrão e com operator<< / operator>> simétricos.
template <typename T>
class FileRepository : public Repository<T> {
public:
    explicit FileRepository(std::string path) : path_(std::move(path)) {}

    void save(const T& entity) override {
        std::ofstream out(path_, std::ios::app);
        if (!out) {
            throw std::runtime_error("Não foi possível abrir para escrita: " + path_);
        }
        out << entity << '\n';
    }

    // Arquivo inexistente equivale a repositório vazio.
    std::vector<T> list() const override {
        std::vector<T> items;
        std::ifstream in(path_);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {  // arquivos salvos no Windows
                line.pop_back();
            }
            if (line.empty()) {
                continue;
            }
            std::istringstream stream(line);
            T entity;
            if (!(stream >> entity)) {
                throw std::runtime_error("Linha inválida em " + path_ + ": " + line);
            }
            items.push_back(std::move(entity));
        }
        return items;
    }

    void clear() override {
        std::ofstream out(path_, std::ios::trunc);
        if (!out) {
            throw std::runtime_error("Não foi possível abrir para escrita: " + path_);
        }
    }

private:
    std::string path_;
};

}  // namespace repo
