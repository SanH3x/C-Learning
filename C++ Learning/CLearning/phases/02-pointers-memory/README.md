# Fase 2 — Ponteiros e gerenciamento de memória

| Alvo | Fonte | O que demonstra |
|------|-------|-----------------|
| `p02_smart_pointers` | [`examples/smart_pointers.cpp`](examples/smart_pointers.cpp) | `unique_ptr` (posse exclusiva) e `shared_ptr` (contagem de referências) |
| `p02_buffer` | [`buffer/`](buffer) | Classe com memória própria seguindo a Regra dos Cinco |

## Checkpoint: `Buffer`

Array dinâmico de `int` com `new[]`/`delete[]` manuais, implementando:

- construtor de cópia e atribuição por cópia (*copy-and-swap*, com garantia forte de exceção)
- construtor de movimento e atribuição por movimento (`noexcept`, sem realocar)
- acesso com verificação de limites (`set` retorna `bool`, `get` retorna `std::optional`)

`p02_buffer` imprime se cada operação reaproveita ou duplica o bloco de memória. Os testes verificam, por exemplo, que o movimento mantém o mesmo ponteiro e esvazia a origem.

## Verificando vazamentos

Com o preset `asan` (AddressSanitizer + UBSan), todos os testes rodam detectando vazamentos e acessos inválidos:

```bash
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
```

Também é possível executar `p02_buffer` sob Valgrind: `valgrind --leak-check=full ./build/debug/bin/p02_buffer`.
