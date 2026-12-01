# Roadmap

A trilha tem oito fases. Cada fase fica em `phases/<NN>-<tema>/` com um README próprio explicando o que foi estudado e como executar os exemplos.

| Fase | Tema | Objetivo | Status |
|------|------|----------|--------|
| 1 | Fundamentos | Sintaxe, funções (sobrecarga), structs, entrada e saída | Concluída |
| 2 | Ponteiros e gerenciamento de memória | Smart pointers, RAII, Regra dos Cinco, semântica de movimento | Concluída |
| 3 | POO e templates | Herança, polimorfismo, interfaces abstratas, templates, padrão Repository | Concluída |
| 4 | STL | Containers, adaptadores, iteradores e algoritmos | Concluída |
| 5 | C++ moderno | `optional`, lambdas, `std::async`/`future` | Concluída |
| 6 | Back-end | API REST com Crow e SQLite, CMake | Concluída |
| 7 | Data science | Álgebra linear com Eigen, interoperabilidade com Python (pybind11), LibTorch | Planejada |
| 8 | Boas práticas | Testes, CI, sanitizers, Valgrind, GDB | Em andamento |

## Fase 8 — o que já existe no repositório

- Testes unitários com GoogleTest nas Fases 1, 2 e 3 e na Tasks API
- CI no GitHub Actions: build com warnings como erro, testes, AddressSanitizer/UBSan e checagem de formatação
- Valgrind usado na Fase 2 para estudar *memory leaks*
- Pendente: GDB, cobertura de testes e *fuzzing*/benchmarks

## Próximos passos da Tasks API

- Autenticação (JWT ou API key) via *middleware* do Crow
- CORS e *rate limiting*
- Migrações versionadas do schema
- Dockerfile
- Job de CI no Windows (MSYS2/UCRT64)
