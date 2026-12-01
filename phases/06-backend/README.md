# Fase 6 — Back-end

| Alvo | Fonte | O que demonstra |
|------|-------|-----------------|
| `p06_crow_basics` | [`crow-basics/`](crow-basics) | Primeiros passos com Crow: rotas, parâmetros de URL, query string e JSON |
| `tasks_api` | [`projects/tasks-api`](../../projects/tasks-api) | Checkpoint da fase: API REST completa com SQLite e testes |

## `crow-basics`

Rotas de aprendizado em `http://localhost:8080`:

| Rota | Mostra |
|------|--------|
| `GET /saude` | Rota simples |
| `GET /usuarios/<id>` | Parâmetro de URL tipado |
| `GET /buscar?termo=cpp` | Query string e resposta 400 |
| `POST /usuarios` | Corpo JSON, validação e `201 Created` |

```bash
./build/release/bin/p06_crow_basics
curl localhost:8080/usuarios/1
curl -X POST localhost:8080/usuarios -H "Content-Type: application/json" -d '{"nome":"Ana"}'
```
