# C++ para Back-end & Data Science

[![CI](https://github.com/SanH3x/C-Learning/actions/workflows/ci.yml/badge.svg)](https://github.com/SanH3x/C-Learning/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![CMake](https://img.shields.io/badge/build-CMake-064F8C)
[![License: MIT](https://img.shields.io/badge/license-MIT-green)](LICENSE)

Trilha de estudo estruturada em C++, com foco em aplicação prática para vagas de **desenvolvedor back-end** e **data science**. Cada fase tem exemplos comentados e um checkpoint; o resultado mais completo é a **[Tasks API](projects/tasks-api)**, uma API REST com testes automatizados.

O estudo é conduzido em paralelo à graduação, com ênfase em fundamentos sólidos (memória, STL, C++ moderno) antes de avançar para frameworks e bibliotecas de mais alto nível.

## Destaque: Tasks API

API REST de tarefas (CRUD completo) em **C++17** com [Crow](https://crowcpp.org/) e **SQLite**.

- Rotas `GET/POST /tasks` e `GET/PUT/PATCH/DELETE /tasks/{id}`, com filtro, paginação e erros padronizados em JSON
- Camada de dados separada das rotas, com *prepared statements* e RAII para `sqlite3_stmt`
- Testes unitários da camada de dados e testes de ponta a ponta das rotas (sem abrir socket), executados no CI
- Contrato descrito em [OpenAPI](projects/tasks-api/docs/openapi.yaml)

```bash
cmake --preset release && cmake --build --preset release
./build/release/bin/tasks_api        # http://localhost:8080
```

Documentação completa: [projects/tasks-api/README.md](projects/tasks-api/README.md).

## Roadmap

| Fase | Tema | Conteúdo | Status |
|------|------|----------|--------|
| [1](phases/01-fundamentals) | Fundamentos | Sobrecarga, structs, I/O, calculadora de média ponderada | Concluída |
| [2](phases/02-pointers-memory) | Ponteiros e memória | Smart pointers, Regra dos Cinco, cópia vs. movimento | Concluída |
| [3](phases/03-oop-templates) | POO e templates | Polimorfismo, interfaces abstratas, padrão Repository | Concluída |
| [4](phases/04-stl) | STL | Containers, adaptadores, iteradores, algoritmos | Concluída |
| [5](phases/05-modern-cpp) | C++ moderno | `optional`, lambdas, `std::async`/`future` | Concluída |
| [6](phases/06-backend) | Back-end | Crow, REST, SQLite, CMake | Concluída |
| [7](phases/07-datascience) | Data Science | Eigen, pybind11, LibTorch | Concluída |
| 8 | Boas práticas | Testes, CI, sanitizers, Valgrind, GDB | Em andamento |

Detalhes e próximos passos em [docs/ROADMAP.md](docs/ROADMAP.md).

## Estrutura do repositório

```
.
├── phases/                     # Trilha de estudo, uma pasta por fase
│   ├── 01-fundamentals/
│   ├── 02-pointers-memory/
│   ├── 03-oop-templates/
│   ├── 04-stl/
│   ├── 05-modern-cpp/
│   └── 06-backend/
├── projects/
│   └── tasks-api/              # Projeto de portfólio (API REST + testes)
├── cmake/                      # Módulos CMake compartilhados (warnings, GoogleTest, Crow)
├── docs/                       # Roadmap e guia de ambiente
├── .github/workflows/ci.yml    # Build, testes, sanitizers e formatação
├── CMakePresets.json
└── CMakeLists.txt
```

## Como compilar

Requisitos: compilador C++17 (GCC, Clang ou MSVC), CMake ≥ 3.25 e Ninja. A Fase 6 e a Tasks API também precisam de SQLite3 instalado; Crow, Asio e GoogleTest são baixados automaticamente na primeira configuração, em versões fixas e verificadas por hash. Instruções para MSYS2/UCRT64, Linux e vcpkg em [docs/SETUP.md](docs/SETUP.md).

```bash
cmake --preset release            # configura em build/release
cmake --build --preset release    # compila tudo (exemplos, testes e API)
ctest --preset release            # roda os testes
./build/release/bin/p04_vector    # executa um exemplo (no Windows: .\build\release\bin\p04_vector.exe)
```

Outros presets: `debug`, `asan` (AddressSanitizer + UBSan, Linux/macOS) e `ci` (warnings como erro). Para compilar sem back-end: `-DCLEARNING_BUILD_BACKEND=OFF`.

Os executáveis seguem o padrão `p<fase>_<nome>`, por exemplo `p02_buffer`, `p04_unordered_map`, `p06_crow_basics`.

## Tecnologias

- **Linguagem:** C++17 (STL, RAII, smart pointers, move semantics, templates)
- **Concorrência:** `std::async`, `std::future`, `std::mutex`
- **Back-end:** Crow, SQLite (C API), REST/JSON
- **Build e qualidade:** CMake + presets, GoogleTest, GitHub Actions, AddressSanitizer/UBSan, clang-format

## Sobre

Estudante de graduação com foco em programação e ciência de dados, construindo base técnica em C++ como complemento ao trabalho já desenvolvido em Python (ver [PortifolioPython](https://github.com/SanH3x/PortifolioPython)).

Feedback e sugestões são bem-vindos via issues. Licença: [MIT](LICENSE).

Observação: Se estiver usando a skill Ponytail, digite /ponytail [full]