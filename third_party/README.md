# third_party

Bibliotecas externas usadas pelo projeto, copiadas (vendored) para dentro do repositório. Assim o build não depende de gerenciador de pacotes nem de instalação global no sistema.

## Conteúdo

| Pasta | Biblioteca | Função no projeto | Licença |
|---|---|---|---|
| `crow/include/` | [Crow](https://github.com/CrowCpp/Crow) | Micro-framework HTTP: define rotas, lê parâmetros, query string e corpo JSON, devolve respostas | BSD-3-Clause |
| `asio/include/` | [Asio standalone](https://github.com/chriskohlhoff/asio) | Biblioteca de rede assíncrona (sockets, timers). O Crow usa para escutar a porta e atender conexões | Boost Software License 1.0 |

Versão utilizada: `____` (preencha com a tag ou commit copiado, ex.: `v1.2.0`, para facilitar atualizações futuras).

## Estrutura esperada

```
third_party/
├── README.md
├── crow/
│   └── include/
│       ├── crow.h
│       └── crow/          (demais headers do Crow)
└── asio/
    └── include/
        ├── asio.hpp
        └── asio/          (demais headers do Asio)
```

Os caminhos precisam ser exatamente estes, porque o `CMakeLists.txt` do projeto aponta para `third_party/crow/include` e `third_party/asio/include`.

## Como o projeto usa estas pastas

No `CMakeLists.txt`:

- `target_include_directories` adiciona as duas pastas `include` ao caminho de busca do compilador, então `#include "crow.h"` e `#include <asio.hpp>` são encontrados.
- `ASIO_STANDALONE` diz ao Asio para funcionar sem o Boost.
- `ws2_32` e `mswsock` são linkados no Windows, porque o Asio usa sockets do Windows.

Nenhum código dentro de `third_party/` deve ser editado. Se for preciso ajustar algo, faça no código do projeto, em `src/`.

## Como atualizar

1. Baixe a nova versão do repositório oficial.
2. Substitua o conteúdo da pasta `include` correspondente.
3. Atualize o campo "Versão utilizada" acima.
4. Rode o build e os testes das rotas para confirmar que nada quebrou.

## Por que não usar submódulo ou vcpkg?

Vendoring simplifica o estudo e evita o problema de toolchain que apareceu com o vcpkg dentro do workspace. Para projetos maiores, ou quando várias bibliotecas precisam de atualização frequente, vale migrar para `FetchContent` no CMake ou para o vcpkg instalado fora do projeto.

## Licenças

Ao copiar código de terceiros para o repositório, mantenha o arquivo de licença original junto dele (`LICENSE` ou o texto que vem no cabeçalho dos headers). Se o repositório for público, isso é obrigatório pelas duas licenças acima.
