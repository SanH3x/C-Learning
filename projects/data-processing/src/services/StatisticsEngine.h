#pragma once
#include <vector>
#include <optional>
#include <expected>
#include <algorithm>
#include <cmath>
#include <numeric>
#include "CsvParser.h"
#include "../models/Statistics.h"

namespace stats {

inline std::optional<EstatisticaColuna> calcular(const std::string& nomeColuna,
                                                   std::vector<double> valores)
{
    if (valores.empty())
        return std::nullopt; // coluna sem nenhum valor numerico

    std::sort(valores.begin(), valores.end());

    EstatisticaColuna e;
    e.coluna = nomeColuna;
    e.quantidade = static_cast<int>(valores.size());
    e.minimo = valores.front();
    e.maximo = valores.back();

    double soma = std::accumulate(valores.begin(), valores.end(), 0.0);
    e.media = soma / valores.size();

    auto percentil = [&](double p) {
        double posicao = p * (valores.size() - 1);
        size_t indiceBaixo = static_cast<size_t>(std::floor(posicao));
        size_t indiceAlto = static_cast<size_t>(std::ceil(posicao));
        if (indiceBaixo == indiceAlto) return valores[indiceBaixo];
        double fracao = posicao - indiceBaixo;
        return valores[indiceBaixo] + fracao * (valores[indiceAlto] - valores[indiceBaixo]);
    };

    e.mediana = percentil(0.5);
    e.q1 = percentil(0.25);
    e.q3 = percentil(0.75);

    double somaDesvios = 0.0;
    for (double v : valores)
        somaDesvios += (v - e.media) * (v - e.media);

    e.desvioPadrao = valores.size() > 1
        ? std::sqrt(somaDesvios / (valores.size() - 1)) // desvio padrao amostral
        : 0.0;

    return e;
}

// Calcula estatisticas para todas as colunas que tiverem pelo menos
// um valor numerico. Colunas puramente textuais sao ignoradas em
// silencio (ex: uma coluna "nome").
inline std::vector<EstatisticaColuna> calcularTodasAsColunas(const CsvParseado& dados)
{
    std::vector<EstatisticaColuna> resultado;

    for (size_t col = 0; col < dados.cabecalho.size(); col++)
    {
        std::vector<double> valores;

        for (const auto& linha : dados.linhas)
        {
            if (auto numero = csv::paraNumero(linha[col]))
                valores.push_back(*numero);
        }

        if (auto estatistica = calcular(dados.cabecalho[col], std::move(valores)))
            resultado.push_back(*estatistica);
    }

    return resultado;
}

enum class Operador { Igual, Diferente, Maior, MaiorOuIgual, Menor, MenorOuIgual };

inline std::optional<Operador> operadorDeTexto(const std::string& texto)
{
    if (texto == "eq")  return Operador::Igual;
    if (texto == "neq") return Operador::Diferente;
    if (texto == "gt")  return Operador::Maior;
    if (texto == "gte") return Operador::MaiorOuIgual;
    if (texto == "lt")  return Operador::Menor;
    if (texto == "lte") return Operador::MenorOuIgual;
    return std::nullopt;
}

inline bool comparar(double valor, Operador op, double referencia)
{
    switch (op) {
        case Operador::Igual:        return valor == referencia;
        case Operador::Diferente:    return valor != referencia;
        case Operador::Maior:        return valor > referencia;
        case Operador::MaiorOuIgual: return valor >= referencia;
        case Operador::Menor:        return valor < referencia;
        case Operador::MenorOuIgual: return valor <= referencia;
    }
    return false;
}

// Filtra linhas por uma coluna numerica. Retorna erro se a coluna nao
// existir ou o operador for invalido -- a rota HTTP decide o status
// 400 a devolver com essa mensagem.
inline std::expected<CsvParseado, std::string> filtrar(const CsvParseado& dados,
                                                         const std::string& colunaFiltro,
                                                         const std::string& operadorTexto,
                                                         double valorReferencia)
{
    auto it = std::find(dados.cabecalho.begin(), dados.cabecalho.end(), colunaFiltro);
    if (it == dados.cabecalho.end())
        return std::unexpected("Coluna '" + colunaFiltro + "' nao existe no dataset");

    auto operador = operadorDeTexto(operadorTexto);
    if (!operador)
        return std::unexpected("Operador '" + operadorTexto + "' invalido (use eq, neq, gt, gte, lt, lte)");

    size_t indiceColuna = static_cast<size_t>(std::distance(dados.cabecalho.begin(), it));

    CsvParseado filtrado;
    filtrado.cabecalho = dados.cabecalho;

    for (const auto& linha : dados.linhas)
    {
        auto numero = csv::paraNumero(linha[indiceColuna]);
        if (numero && comparar(*numero, *operador, valorReferencia))
            filtrado.linhas.push_back(linha);
    }

    return filtrado;
}

} // namespace stats
