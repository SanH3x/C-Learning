#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <optional>
#include <expected>

struct CsvParseado {
    std::vector<std::string> cabecalho;
    std::vector<std::vector<std::string>> linhas;
};

namespace csv {

inline std::string aparar(const std::string& texto)
{
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return "";
    size_t fim = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fim - inicio + 1);
}

inline std::vector<std::string> dividirLinha(const std::string& linha)
{
    std::vector<std::string> campos;
    std::stringstream ss(linha);
    std::string campo;

    while (std::getline(ss, campo, ','))
        campos.push_back(aparar(campo));

    return campos;
}

// Faz o parsing e valida que todas as linhas tem o mesmo numero de
// colunas que o cabecalho. Retorna o erro como string em vez de
// lancar excecao -- quem chama decide o status HTTP a devolver.
inline std::expected<CsvParseado, std::string> parsear(const std::string& conteudoCsv)
{
    std::stringstream stream(conteudoCsv);
    std::string linha;

    if (!std::getline(stream, linha))
        return std::unexpected("Arquivo CSV vazio");

    CsvParseado resultado;
    resultado.cabecalho = dividirLinha(linha);

    if (resultado.cabecalho.empty())
        return std::unexpected("Cabecalho do CSV esta vazio");

    int numeroLinha = 1;
    while (std::getline(stream, linha))
    {
        numeroLinha++;

        if (aparar(linha).empty())
            continue; // ignora linhas em branco

        auto campos = dividirLinha(linha);

        if (campos.size() != resultado.cabecalho.size())
        {
            return std::unexpected(
                "Linha " + std::to_string(numeroLinha) +
                " tem " + std::to_string(campos.size()) +
                " colunas, esperado " + std::to_string(resultado.cabecalho.size()));
        }

        resultado.linhas.push_back(std::move(campos));
    }

    if (resultado.linhas.empty())
        return std::unexpected("CSV nao contem linhas de dados, apenas cabecalho");

    return resultado;
}

// Tenta converter uma celula para numero. nullopt se nao for numerica
// (texto, vazio, etc). Celulas nao numericas sao ignoradas no calculo
// estatistico daquela coluna, em vez de derrubar o processamento inteiro.
inline std::optional<double> paraNumero(const std::string& valor)
{
    if (valor.empty()) return std::nullopt;

    try {
        size_t posicoesProcessadas = 0;
        double numero = std::stod(valor, &posicoesProcessadas);

        if (posicoesProcessadas != valor.size())
            return std::nullopt; // sobrou texto depois do numero, ex: "12kg"

        return numero;
    } catch (...) {
        return std::nullopt;
    }
}

} // namespace csv
