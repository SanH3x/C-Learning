#pragma once
#include <pqxx/pqxx>
#include <vector>
#include "../models/Statistics.h"
#include "../db/Database.h"

namespace repo {

class StatisticsRepository {
public:
    void salvar(int datasetId, int jobId, const std::vector<EstatisticaColuna>& estatisticas)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        for (const auto& e : estatisticas)
        {
            txn.exec(
                "INSERT INTO statistics (dataset_id, job_id, coluna, quantidade, media, "
                "mediana, desvio_padrao, minimo, maximo, q1, q3) "
                "VALUES ($1,$2,$3,$4,$5,$6,$7,$8,$9,$10,$11)",
                pqxx::params{
                    datasetId, jobId, e.coluna, e.quantidade, e.media,
                    e.mediana, e.desvioPadrao, e.minimo, e.maximo, e.q1, e.q3
                });
        }

        txn.commit();
    }

    // Busca as estatisticas do processamento concluido mais recente.
    std::vector<EstatisticaColuna> buscarMaisRecentePorDataset(int datasetId)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "SELECT coluna, quantidade, media, mediana, desvio_padrao, minimo, maximo, q1, q3 "
            "FROM statistics "
            "WHERE dataset_id = $1 AND job_id = ("
            "    SELECT id FROM jobs WHERE dataset_id = $1 AND status = 'completed' "
            "    ORDER BY id DESC LIMIT 1"
            ")",
            pqxx::params{datasetId});

        std::vector<EstatisticaColuna> lista;
        for (pqxx::result::size_type i = 0; i < resultado.size(); ++i)
        {
            auto&& linha = resultado[i];

            EstatisticaColuna e;
            e.coluna = linha["coluna"].as<std::string>();
            e.quantidade = linha["quantidade"].as<int>();
            e.media = linha["media"].as<double>();
            e.mediana = linha["mediana"].as<double>();
            e.desvioPadrao = linha["desvio_padrao"].as<double>();
            e.minimo = linha["minimo"].as<double>();
            e.maximo = linha["maximo"].as<double>();
            e.q1 = linha["q1"].as<double>();
            e.q3 = linha["q3"].as<double>();
            lista.push_back(e);
        }

        return lista;
    }
};

} // namespace repo
