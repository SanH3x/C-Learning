# Fase 4 — STL

Um exemplo executável por componente da biblioteca padrão. Alvos: `p04_<nome>` (ex.: `p04_vector`).

| Categoria | Pasta | Exemplos |
|-----------|-------|----------|
| Containers sequenciais | [`examples/sequence`](examples/sequence) | `array`, `vector`, `deque`, `list`, `forward_list` |
| Adaptadores | [`examples/adapters`](examples/adapters) | `stack`, `queue`, `priority_queue` |
| Containers associativos | [`examples/associative`](examples/associative) | `set`, `multiset`, `map`, `multimap` |
| Containers não ordenados (hash) | [`examples/unordered`](examples/unordered) | `unordered_set`, `unordered_map`, `unordered_multimap` |
| Utilitários | [`examples/utilities`](examples/utilities) | `pair`, `tuple` |
| Iteradores e algoritmos | [`examples`](examples) | `iterators`, `algorithms` |

## Checkpoint: relatório de vendas

[`sales_report.cpp`](sales_report.cpp) combina `accumulate`, `sort`, `transform` e `unordered_map` em um pequeno relatório (alvo `p04_sales_report`).

## Guia rápido de escolha

| Necessidade | Container |
|-------------|-----------|
| Sequência com acesso por índice | `vector` |
| Inserção/remoção nas duas pontas | `deque` |
| Inserção no meio sem deslocar elementos | `list` |
| Valores únicos e ordenados | `set` |
| Chave → valor ordenado por chave | `map` |
| Busca/contagem rápida sem ordem | `unordered_map` / `unordered_set` |
