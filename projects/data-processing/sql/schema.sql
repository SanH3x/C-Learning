-- Schema do Data Processing API
-- Rode com: psql -U postgres -d data_processing -f sql/schema.sql

CREATE TABLE IF NOT EXISTS datasets (
    id                      SERIAL PRIMARY KEY,
    nome                    TEXT NOT NULL,
    nome_arquivo_original   TEXT,
    quantidade_linhas       INTEGER NOT NULL,
    quantidade_colunas      INTEGER NOT NULL,
    colunas                 TEXT[] NOT NULL,
    dados_brutos            TEXT NOT NULL, -- conteudo original do CSV
    criado_em               TIMESTAMP NOT NULL DEFAULT now()
);

CREATE TABLE IF NOT EXISTS jobs (
    id              SERIAL PRIMARY KEY,
    dataset_id      INTEGER NOT NULL REFERENCES datasets(id) ON DELETE CASCADE,
    status          TEXT NOT NULL DEFAULT 'pending', -- pending | running | completed | failed
    mensagem_erro   TEXT,
    criado_em       TIMESTAMP NOT NULL DEFAULT now(),
    finalizado_em   TIMESTAMP
);

CREATE TABLE IF NOT EXISTS statistics (
    id              SERIAL PRIMARY KEY,
    dataset_id      INTEGER NOT NULL REFERENCES datasets(id) ON DELETE CASCADE,
    job_id          INTEGER NOT NULL REFERENCES jobs(id) ON DELETE CASCADE,
    coluna          TEXT NOT NULL,
    quantidade      INTEGER NOT NULL,
    media           DOUBLE PRECISION NOT NULL,
    mediana         DOUBLE PRECISION NOT NULL,
    desvio_padrao   DOUBLE PRECISION NOT NULL,
    minimo          DOUBLE PRECISION NOT NULL,
    maximo          DOUBLE PRECISION NOT NULL,
    q1              DOUBLE PRECISION NOT NULL,
    q3              DOUBLE PRECISION NOT NULL,
    criado_em       TIMESTAMP NOT NULL DEFAULT now()
);

CREATE INDEX IF NOT EXISTS idx_jobs_dataset_id       ON jobs(dataset_id);
CREATE INDEX IF NOT EXISTS idx_statistics_dataset_id ON statistics(dataset_id);
CREATE INDEX IF NOT EXISTS idx_statistics_job_id     ON statistics(job_id);
