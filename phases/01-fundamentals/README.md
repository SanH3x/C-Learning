# Fase 1 — Fundamentos

Sintaxe básica, funções, structs e entrada/saída no terminal.

| Alvo | Fonte | O que demonstra |
|------|-------|-----------------|
| `p01_overloaded_average` | [`examples/overloaded_average.cpp`](examples/overloaded_average.cpp) | Sobrecarga de funções (média de 2 ou 3 notas) |
| `p01_weighted_average` | [`weighted_average/`](weighted_average) | Calculadora de média ponderada interativa |

## Checkpoint: calculadora de média ponderada

A lógica de cálculo fica em uma biblioteca (`weighted_average`) separada da interface de linha de comando, o que permite testá-la sem interação. A CLI valida a entrada (número inválido, peso negativo, fim de arquivo) e aceita vírgula como separador decimal.

- Biblioteca: `weighted_average/include` e `weighted_average/src/weighted_average.cpp`
- CLI: `weighted_average/src/main.cpp`
- Testes: `weighted_average/tests/weighted_average_test.cpp`

```bash
./build/release/bin/p01_weighted_average
ctest --preset release -R WeightedAverage
```
