#pragma once
#include <pqxx/pqxx>
#include <optional>
#include <vector>
#include "../models/Job.h"
#include "../db/Database.h"

namespace repo {

class JobRepository {
public:
    int criar(int datasetId)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "INSERT INTO jobs (dataset_id, status) VALUES ($1, 'pending') RETURNING id",
            pqxx::params{datasetId});

        txn.commit();
        return resultado[0][0].as<int>();
    }

    void atualizarStatus(int jobId, JobStatus status,
                          std::optional<std::string> mensagemErro = std::nullopt)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        bool finalizado = (status == JobStatus::Concluido || status == JobStatus::Falhou);

        txn.exec(
            "UPDATE jobs SET status = $1, mensagem_erro = $2, "
            "finalizado_em = CASE WHEN $3 THEN now() ELSE finalizado_em END "
            "WHERE id = $4",
            pqxx::params{
                jobStatusParaTexto(status),
                mensagemErro ? *mensagemErro : std::string(),
                finalizado,
                jobId
            });

        txn.commit();
    }

    std::optional<Job> buscarPorId(int id)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "SELECT id, dataset_id, status, mensagem_erro, criado_em, finalizado_em "
            "FROM jobs WHERE id = $1",
            pqxx::params{id});

        if (resultado.empty())
            return std::nullopt;

        return paraJob(resultado, 0);
    }

    std::vector<Job> listarPorDataset(int datasetId)
    {
        auto conexao = db::conectar();
        pqxx::work txn(conexao);

        auto resultado = txn.exec(
            "SELECT id, dataset_id, status, mensagem_erro, criado_em, finalizado_em "
            "FROM jobs WHERE dataset_id = $1 ORDER BY id DESC",
            pqxx::params{datasetId});

        std::vector<Job> lista;
        for (pqxx::result::size_type i = 0; i < resultado.size(); ++i)
            lista.push_back(paraJob(resultado, i));

        return lista;
    }

private:
    // Recebe resultado + indice (e nao pqxx::row) por compatibilidade
    // com as versoes novas do libpqxx, onde resultado[i] e um row_ref.
    Job paraJob(const pqxx::result& resultado, pqxx::result::size_type i)
    {
        auto&& linha = resultado[i];

        Job j;
        j.id = linha["id"].as<int>();
        j.datasetId = linha["dataset_id"].as<int>();
        j.status = jobStatusDeTexto(linha["status"].as<std::string>()).value_or(JobStatus::Pendente);

        if (!linha["mensagem_erro"].is_null())
            j.mensagemErro = linha["mensagem_erro"].as<std::string>();

        j.criadoEm = linha["criado_em"].as<std::string>();

        if (!linha["finalizado_em"].is_null())
            j.finalizadoEm = linha["finalizado_em"].as<std::string>();

        return j;
    }
};

} // namespace repo
