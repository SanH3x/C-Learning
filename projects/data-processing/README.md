# Data Processing API

Serviço back-end em C++ que recebe conjuntos de dados em CSV, processa-os de forma assíncrona e disponibiliza métricas estatísticas via API REST. Projeto co-relaciona as Fases 6 e 7 do [roteiro de estudo de C++](../../README.md), combinando back-end (API, concorrência, PostgreSQL) com data science (estatística descritiva, filtragem).

## Arquitetura

```
src/
├── main.cpp
├── config/        → leitura da string de conexão (variável de ambiente)
├── db/             → wrapper de conexão com o PostgreSQL (libpqxx)
├── models/         → structs de domínio (Dataset, Job, EstatisticaColuna)
├── services/       → lógica pura: parsing de CSV, cálculo estatístico, gerenciador de jobs
├── repositories/   → acesso a dados (uma classe por tabela)
└── api/            → rotas Crow, tradução entre JSON e os models
```

Camadas separadas: `api/` nunca executa SQL diretamente, `services/` não conhece o Crow, `repositories/` não calcula estatística. Isso facilita testar cada parte isoladamente e é um ponto que costuma ser perguntado em entrevista de back-end.

## Tratamento de erros

Seguindo o mesmo padrão já usado no projeto de repositórios (Fase 3/5): nenhuma exceção é lançada para fora de `services/` ou `repositories/`. Funções que podem falhar retornam:

- `std::optional<T>` quando a ausência é esperada (coluna sem valor numérico, dataset não encontrado)
- `std::expected<T, std::string>` quando o motivo do erro importa (CSV malformado, coluna/operador de filtro inválido) — a rota HTTP lê `.error()` e decide o status code

> `std::expected` exige C++23. Se seu compilador não suportar (`<expected>` ausente), troque as ocorrências por `std::optional<T>` combinado com um campo de mensagem de erro separado, ou atualize o GCC: `pacman -S mingw-w64-ucrt-x86_64-gcc` no MSYS2.

## Pré-requisitos

- PostgreSQL instalado e rodando (local ou container)
- [vcpkg](https://github.com/microsoft/vcpkg) instalado **fora** da pasta do projeto (evita o problema de detecção de `CMakeLists.txt` que apareceu no projeto do Crow)
- Compilador com suporte a C++23 (GCC 12+/MSYS2 UCRT64 recente, ou MSVC 17.6+)

### Instalando as dependências via vcpkg

```powershell
cd C:\dev\vcpkg
.\vcpkg install crow:x64-windows libpqxx:x64-windows
.\vcpkg integrate install
```

### Criando o banco

```powershell
psql -U postgres -c "CREATE DATABASE data_processing;"
psql -U postgres -d data_processing -f sql/schema.sql
```

### Configurando a conexão

Copie `.env.example` para `.env` (ou defina a variável de ambiente diretamente) e ajuste usuário/senha:

```
DATABASE_URL=host=localhost port=5432 dbname=data_processing user=postgres password=sua_senha
```

No PowerShell, para testar rapidamente sem arquivo `.env`:
```powershell
$env:DATABASE_URL = "host=localhost port=5432 dbname=data_processing user=postgres password=sua_senha"
```

## Build

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_TOOLCHAIN_FILE=C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build
.\build\data_processing_api.exe
```

Servidor sobe em `http://localhost:8080`.

## Endpoints

### `POST /api/datasets` — enviar conjunto de dados

```bash
curl -X POST "localhost:8080/api/datasets?nome=vendas" --data-binary @vendas.csv
```

Resposta (201):
```json
{
  "id": 1,
  "nome": "vendas",
  "quantidade_linhas": 150,
  "quantidade_colunas": 4,
  "colunas": ["id", "produto", "preco", "quantidade"],
  "criado_em": "2026-12-14 10:00:00"
}
```

### `GET /api/datasets` — listar conjuntos

```bash
curl localhost:8080/api/datasets
```

### `POST /api/datasets/{id}/process` — processar dados

```bash
curl -X POST localhost:8080/api/datasets/1/process
```

Resposta (202 — processamento iniciado em background):
```json
{ "job_id": 7, "status": "pending", "mensagem": "Processamento iniciado. Consulte GET /api/jobs/7" }
```

### `GET /api/jobs/{id}` — consultar processamento

```bash
curl localhost:8080/api/jobs/7
```

```json
{ "id": 7, "dataset_id": 1, "status": "completed", "criado_em": "...", "finalizado_em": "..." }
```

Valores possíveis de `status`: `pending`, `running`, `completed`, `failed` (com `mensagem_erro` preenchido nesse último caso).

### `GET /api/datasets/{id}/statistics` — consultar estatísticas

```bash
curl localhost:8080/api/datasets/1/statistics
```

```json
{
  "dataset_id": 1,
  "filtro_aplicado": false,
  "estatisticas": [
    { "coluna": "preco", "quantidade": 150, "media": 49.9, "mediana": 45.0, "desvio_padrao": 12.3, "minimo": 10.0, "maximo": 99.9, "q1": 30.0, "q3": 65.0 }
  ]
}
```

**Com filtragem** (recalcula na hora, sem precisar reprocessar o job):
```bash
curl "localhost:8080/api/datasets/1/statistics?filter_column=preco&filter_op=gt&filter_value=50"
```

Operadores disponíveis: `eq`, `neq`, `gt`, `gte`, `lt`, `lte`.

### `GET /api/datasets/{id}/jobs` — histórico de processamento (extra)

```bash
curl localhost:8080/api/datasets/1/jobs
```

Lista todos os jobs já disparados para aquele dataset, do mais recente ao mais antigo — útil para auditar reprocessamentos.

## Decisões de design (para falar em entrevista)

- **Processamento assíncrono com `std::thread` + status em banco**: a rota `process` não bloqueia a requisição; o estado do job vive no Postgres, não em memória, então sobrevive a um restart do servidor.
- **Dados brutos armazenados como texto**: simplifica o projeto de estudo, mas para um dataset grande o ideal é normalizar em uma tabela de linhas, ou armazenar em object storage (S3/MinIO) e guardar só a referência.
- **Uma conexão por requisição**: evita problemas de concorrência entre threads do Crow sem complexidade de pool — trade-off razoável para esse volume, mas o próximo passo natural em um projeto maior é implementar um pool de conexões.
- **Filtragem sob demanda**: em vez de pré-calcular todas as combinações de filtro possíveis, o filtro reprocessa o CSV na hora — simples e correto, mas cresce linearmente com o tamanho do dataset; para arquivos muito grandes, valeria mover os dados para uma tabela real e filtrar via SQL.

## Próximos passos possíveis

- Autenticação (API key ou JWT) nas rotas de escrita
- Paginação em `GET /api/datasets`
- Exportar estatísticas como CSV (`Accept: text/csv`)
- Testes automatizados com Google Test para `CsvParser` e `StatisticsEngine` (são funções puras, fáceis de testar isoladamente)
