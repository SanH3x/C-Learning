# Tasks API — REST em C++ com Crow + SQLite

API REST de tarefas (CRUD completo) escrita em **C++17**, usando o micro-framework **[Crow](https://crowcpp.org/)** para HTTP/JSON e a **C API do SQLite** para persistência.

## Funcionalidades

- CRUD completo de `tasks` (criar, listar, buscar, substituir, atualizar parcialmente, remover)
- Filtro (`done`) e paginação (`limit`/`offset`) na listagem
- Validação de entrada com respostas de erro em JSON
- *Prepared statements* em todas as consultas (sem SQL injection)
- Conexão SQLite com RAII (`sqlite3_stmt` sempre finalizado) e proteção por `std::mutex`, pronta para o modo `multithreaded()` do Crow
- Exceções inesperadas viram `500` com corpo JSON (sem derrubar o servidor)
- Configuração por variáveis de ambiente, com validação da porta
- Testes unitários e de ponta a ponta das rotas, executados no CI
- Contrato descrito em [`docs/openapi.yaml`](docs/openapi.yaml)

## Estrutura

```
.
├── CMakeLists.txt
├── include/tasks/
│   ├── task.hpp          # Task e TaskPatch
│   ├── database.hpp      # camada de dados (SQLite)
│   ├── validation.hpp    # validação do corpo JSON
│   ├── routes.hpp        # registro das rotas HTTP
│   ├── config.hpp        # configuração por variáveis de ambiente
│   └── text_utils.hpp    # trim e parse_int
├── src/                  # implementações + main.cpp
├── tests/                # GoogleTest: database, validação, config e rotas
└── docs/
    ├── openapi.yaml      # especificação OpenAPI 3.0
    └── requests.http     # requisições prontas (extensão REST Client do VSCode)
```

Três alvos de biblioteca separam as responsabilidades: `tasks_core` (SQLite e configuração, sem dependência de HTTP), `tasks_http` (validação e rotas, depende do Crow) e o executável `tasks_api`, que só monta as peças.

## Pré-requisitos

- Compilador C++17 (GCC 9+, Clang 10+, MSVC 2019+), CMake ≥ 3.25 e Ninja
- SQLite3 com cabeçalhos (`libsqlite3-dev` / `mingw-w64-ucrt-x86_64-sqlite3`)

Crow e Asio são baixados automaticamente pelo CMake (versões fixas, verificadas por hash). Se já houver Crow instalado (por exemplo via vcpkg), ele é usado no lugar. Veja [docs/SETUP.md](../../docs/SETUP.md) para o passo a passo no MSYS2/UCRT64 e no Linux.

## Compilar, testar e executar

A partir da raiz do repositório:

```bash
cmake --preset release
cmake --build --preset release
ctest --preset release -R "Config|Database|ParsePatch|TextUtils|ApiTest"
./build/release/bin/tasks_api          # no Windows: .\build\release\bin\tasks_api.exe
```

Ou só este projeto, isolado:

```bash
cmake -S projects/tasks-api -B build-api -G Ninja
cmake --build build-api
./build-api/bin/tasks_api
```

A API sobe em `http://localhost:8080` e cria o arquivo `tasks.db` no diretório atual (ignorado pelo Git).

### Configuração

| Variável   | Padrão     | Descrição                                   |
|------------|------------|---------------------------------------------|
| `PORT`     | `8080`     | Porta HTTP (inteiro de 1 a 65535)           |
| `HOST`     | `0.0.0.0`  | Endereço de bind                            |
| `DB_PATH`  | `tasks.db` | Caminho do arquivo SQLite                   |

Exemplo: `PORT=3000 DB_PATH=/tmp/dev.db ./build/release/bin/tasks_api`. Uma `PORT` inválida encerra o programa com mensagem de erro.

## Modelo

| Campo         | Tipo    | Observações                                            |
|---------------|---------|--------------------------------------------------------|
| `id`          | inteiro | Gerado automaticamente                                 |
| `title`       | string  | Obrigatório, 1–200 caracteres (sem espaços nas pontas) |
| `description` | string  | Opcional, até 2000 caracteres, padrão `""`             |
| `done`        | boolean | Opcional, padrão `false`                               |
| `created_at`  | string  | ISO-8601 em UTC, gerado pelo banco                     |

## Endpoints

| Método   | Rota          | Descrição                                            | Sucesso            |
|----------|---------------|------------------------------------------------------|--------------------|
| `GET`    | `/health`     | Verificação de saúde                                 | `200`              |
| `POST`   | `/tasks`      | Cria uma tarefa                                      | `201` + `Location` |
| `GET`    | `/tasks`      | Lista tarefas (`done`, `limit`, `offset`)            | `200`              |
| `GET`    | `/tasks/{id}` | Busca uma tarefa                                     | `200`              |
| `PUT`    | `/tasks/{id}` | Substitui (exige `title`; omitidos voltam ao padrão) | `200`              |
| `PATCH`  | `/tasks/{id}` | Atualiza só os campos enviados                       | `200`              |
| `DELETE` | `/tasks/{id}` | Remove                                               | `204`              |

Parâmetros de `GET /tasks`: `done=true|false`, `limit` (1–200, padrão 50), `offset` (≥ 0, padrão 0).

### Erros

Sempre em JSON: `{"error": "mensagem"}`.

| Código | Quando                                                             |
|--------|--------------------------------------------------------------------|
| `400`  | JSON inválido, campo com tipo/tamanho inválido, parâmetro inválido |
| `404`  | Tarefa ou rota inexistente                                         |
| `500`  | Erro interno inesperado (ex.: falha do SQLite)                     |

## Exemplos (curl)

> No PowerShell use `curl.exe` (e não o alias `curl`) e escape as aspas do JSON, ou use o terminal MSYS2. O arquivo [`docs/requests.http`](docs/requests.http) tem as mesmas chamadas prontas para o VSCode.

```bash
# Criar
curl -i -X POST localhost:8080/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"Estudar Crow","description":"Fase 6 do roadmap"}'

# Listar (apenas concluídas, 10 por página)
curl "localhost:8080/tasks?done=true&limit=10&offset=0"

# Buscar
curl localhost:8080/tasks/1

# Marcar como concluída (parcial)
curl -X PATCH localhost:8080/tasks/1 \
  -H "Content-Type: application/json" -d '{"done":true}'

# Substituir
curl -X PUT localhost:8080/tasks/1 \
  -H "Content-Type: application/json" \
  -d '{"title":"Novo título","description":"Nova descrição","done":false}'

# Remover
curl -i -X DELETE localhost:8080/tasks/1
```

Resposta de `POST /tasks`:

```json
{
  "id": 1,
  "title": "Estudar Crow",
  "description": "Fase 6 do roadmap",
  "done": false,
  "created_at": "2026-11-09T22:13:00Z"
}
```

## Testes

| Arquivo | O que cobre |
|---------|-------------|
| `tests/database_test.cpp` | CRUD, filtro, paginação, PATCH parcial, texto com metacaracteres SQL, persistência entre conexões (SQLite em memória ou arquivo temporário) |
| `tests/validation_test.cpp` | Validação do corpo JSON, `trim` e `parse_int` |
| `tests/config_test.cpp` | Variáveis de ambiente, valores padrão e portas inválidas |
| `tests/routes_test.cpp` | Rotas de ponta a ponta pelo roteador do Crow (`handle_full`), sem abrir socket: status, cabeçalhos, JSON e casos de erro |

## Decisões de projeto

- **Camada de dados separada** (`Database`): as rotas não conhecem SQL, o que facilita testar e trocar o armazenamento.
- **Uma conexão + mutex**: simples e correta para SQLite. O banco usa `WAL` e `busy_timeout` para conviver bem com leituras concorrentes.
- **`PUT` vs `PATCH`**: `PUT` é substituição completa; `PATCH` altera apenas o que foi enviado. Ambos usam o mesmo parser/validador (`TaskPatch`).
- **Uma rota por caminho**: o Crow trata os métodos de cada rota num único handler (`req.method`), evitando conflito de rotas duplicadas.
- **Tratamento central de exceções**: cada handler roda dentro de `guarded(...)`, que converte exceções em `500` JSON e registra o erro no log.
- **Rotas testáveis**: `register_routes(app, db)` recebe o banco por referência, então os testes usam um SQLite em memória.

## Problemas comuns

Veja a tabela em [docs/SETUP.md](../../docs/SETUP.md#problemas-comuns).

## Próximos passos

- Autenticação (JWT / API key) via *middleware* do Crow
- CORS e *rate limiting*
- Migrações versionadas do schema
- Dockerfile
