#pragma once
#include <thread>
#include <expected>
#include "../repositories/DatasetRepository.h"
#include "../repositories/JobRepository.h"
#include "../repositories/StatisticsRepository.h"
#include "CsvParser.h"
#include "StatisticsEngine.h"

namespace servicos {

class JobManager {
public:
    // Cria o job no banco (status "pending") e dispara o processamento
    // em uma thread separada, retornando o id do job imediatamente.
    // A rota HTTP responde rapido (202 Accepted) e quem chamou consulta
    // o progresso depois via GET /api/jobs/{id} -- o mesmo padrao de
    // std::async/thread que vimos na Fase 6, aqui usado para nao bloquear
    // a requisicao enquanto o processamento (potencialmente lento) roda.
    std::expected<int, std::string> iniciar(int datasetId)
    {
        repo::DatasetRepository datasetRepo;
        auto dataset = datasetRepo.buscarPorId(datasetId);

        if (!dataset)
            return std::unexpected("Dataset " + std::to_string(datasetId) + " nao encontrado");

        repo::JobRepository jobRepo;
        int jobId = jobRepo.criar(datasetId);

        std::thread(&JobManager::processar, this, jobId, datasetId).detach();

        return jobId;
    }

private:
    void processar(int jobId, int datasetId)
    {
        repo::JobRepository jobRepo;
        repo::DatasetRepository datasetRepo;
        repo::StatisticsRepository statsRepo;

        jobRepo.atualizarStatus(jobId, JobStatus::Executando);

        auto dadosBrutos = datasetRepo.buscarDadosBrutos(datasetId);
        if (!dadosBrutos)
        {
            jobRepo.atualizarStatus(jobId, JobStatus::Falhou,
                "Dataset nao encontrado durante o processamento");
            return;
        }

        auto csvParseado = csv::parsear(*dadosBrutos);
        if (!csvParseado)
        {
            jobRepo.atualizarStatus(jobId, JobStatus::Falhou, csvParseado.error());
            return;
        }

        auto estatisticas = stats::calcularTodasAsColunas(*csvParseado);

        if (estatisticas.empty())
        {
            jobRepo.atualizarStatus(jobId, JobStatus::Falhou,
                "Nenhuma coluna numerica encontrada para calcular estatisticas");
            return;
        }

        statsRepo.salvar(datasetId, jobId, estatisticas);
        jobRepo.atualizarStatus(jobId, JobStatus::Concluido);
    }
};

} // namespace servicos
