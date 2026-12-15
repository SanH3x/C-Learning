#pragma once
#include <string>
#include <optional>

enum class JobStatus {
    Pendente,
    Executando,
    Concluido,
    Falhou
};

inline std::string jobStatusParaTexto(JobStatus status)
{
    switch (status) {
        case JobStatus::Pendente:   return "pending";
        case JobStatus::Executando: return "running";
        case JobStatus::Concluido:  return "completed";
        case JobStatus::Falhou:     return "failed";
    }
    return "unknown";
}

inline std::optional<JobStatus> jobStatusDeTexto(const std::string& texto)
{
    if (texto == "pending")   return JobStatus::Pendente;
    if (texto == "running")   return JobStatus::Executando;
    if (texto == "completed") return JobStatus::Concluido;
    if (texto == "failed")    return JobStatus::Falhou;
    return std::nullopt;
}

struct Job {
    int id = 0;
    int datasetId = 0;
    JobStatus status = JobStatus::Pendente;
    std::optional<std::string> mensagemErro;
    std::string criadoEm;
    std::optional<std::string> finalizadoEm;
};
