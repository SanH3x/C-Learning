#pragma once
#include <pqxx/pqxx>
#include <vector>
#include <optional>
#include <sstream>
#include "../models/Dataset.h"
#include "../db/Database.h"
#include "../services/CsvParser.h"

namespace repo {

class DatasetRepository {
public:
    int salvar(const std::string& nome,
               const std::string& nomeArquivo,
               const CsvParseado& dados,
               const std::string& conteudoOriginal)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "INSERT INTO datasets (nome, nome_arquivo_original, quantidade_linhas, "
            "quantidade_colunas, colunas, dados_brutos) "
            "VALUES ($1, $2, $3, $4, $5, $6) RETURNING id",
            pqxx::params{
                nome,
                nomeArquivo,
                static_cast<int>(dados.linhas.size()),
                static_cast<int>(dados.cabecalho.size()),
                colunasParaArray(dados.cabecalho),
                conteudoOriginal
            });

        txn.commit();
        return resultado[0][0].as<int>();
    }

    std::vector<Dataset> listar()
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "SELECT id, nome, nome_arquivo_original, quantidade_linhas, "
            "quantidade_colunas, colunas, criado_em "
            "FROM datasets ORDER BY id DESC");

        std::vector<Dataset> lista;
        for (pqxx::result::size_type i = 0; i < resultado.size(); ++i)
            lista.push_back(paraDataset(resultado, i));

        return lista;
    }

    std::optional<Dataset> buscarPorId(int id)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "SELECT id, nome, nome_arquivo_original, quantidade_linhas, "
            "quantidade_colunas, colunas, criado_em "
            "FROM datasets WHERE id = $1",
            pqxx::params{id});

        if (resultado.empty())
            return std::nullopt;

        return paraDataset(resultado, 0);
    }

    std::optional<std::string> buscarDadosBrutos(int id)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "SELECT dados_brutos FROM datasets WHERE id = $1",
            pqxx::params{id});

        if (resultado.empty())
            return std::nullopt;

        return resultado[0][0].as<std::string>();
    }

    void atualizarDados(int id, const std::string& conteudo, int quantidadeLinhas)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        txn.exec(
            "UPDATE datasets SET dados_brutos = $1, quantidade_linhas = $2 WHERE id = $3",
            pqxx::params{conteudo, quantidadeLinhas, id});

        txn.commit();
    }

private:
    std::string colunasParaArray(const std::vector<std::string>& colunas)
    {
        // Monta o literal de array do Postgres: {"col1","col2",...}
        std::string arr = "{";
        for (size_t i = 0; i < colunas.size(); i++)
        {
            if (i > 0) arr += ",";
            arr += "\"" + colunas[i] + "\"";
        }
        arr += "}";
        return arr;
    }

    std::vector<std::string> parsearArrayPostgres(const std::string& texto)
    {
        std::vector<std::string> itens;
        if (texto.size() < 2) return itens;

        std::string limpo = texto.substr(1, texto.size() - 2); // remove { }
        std::stringstream ss(limpo);
        std::string item;

        while (std::getline(ss, item, ','))
        {
            if (!item.empty() && item.front() == '"') item = item.substr(1);
            if (!item.empty() && item.back() == '"') item.pop_back();
            itens.push_back(item);
        }

        return itens;
    }

    // Recebe o resultado e o indice da linha (em vez de um pqxx::row),
    // porque o tipo retornado por resultado[i] mudou entre versoes do
    // libpqxx (row -> row_ref). Assim o codigo funciona nas duas.
    Dataset paraDataset(const pqxx::result& resultado, pqxx::result::size_type i)
    {
        auto&& linha = resultado[i];

        Dataset d;
        d.id = linha["id"].as<int>();
        d.nome = linha["nome"].as<std::string>();
        d.nomeArquivoOriginal = linha["nome_arquivo_original"].as<std::string>();
        d.quantidadeLinhas = linha["quantidade_linhas"].as<int>();
        d.quantidadeColunas = linha["quantidade_colunas"].as<int>();
        d.criadoEm = linha["criado_em"].as<std::string>();
        d.colunas = parsearArrayPostgres(linha["colunas"].as<std::string>());
        return d;
    }
};

} // namespace repo
