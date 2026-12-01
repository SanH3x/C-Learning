# Guia de ambiente

Requisitos: compilador C++17, CMake ≥ 3.25, Ninja e SQLite3 (necessário só para a Fase 6 e a Tasks API). Crow, Asio e GoogleTest são baixados como arquivos `.tar.gz` com hash verificado, então não é preciso ter Git instalado para isso: basta acesso à internet na primeira configuração.

## Windows (MSYS2 / UCRT64)

No terminal **MSYS2 UCRT64**:

```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-sqlite3
```

Depois, na raiz do repositório:

```bash
cmake --preset release
cmake --build --preset release
ctest --preset release
```

Executáveis ficam em `build/release/bin/` (com extensão `.exe`).

## Linux (Debian/Ubuntu)

```bash
sudo apt install build-essential cmake ninja-build libsqlite3-dev
```

## Usando pacotes instalados (vcpkg)

O CMake procura primeiro pacotes instalados e só baixa as dependências se não os encontrar:

```bash
vcpkg install crow sqlite3 gtest
cmake --preset release -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake
```

## VSCode: IntelliSense sem achar `crow.h`

O CMake gera `build/<preset>/compile_commands.json`. Com a extensão **CMake Tools**, escolha um preset e o IntelliSense passa a usar esse arquivo. Sem ela, aponte manualmente em `.vscode/settings.json`:

```json
{
  "C_Cpp.default.compileCommands": "${workspaceFolder}/build/debug/compile_commands.json"
}
```

## Problemas comuns

| Sintoma | Solução |
|---|---|
| `SQLite3 não encontrado: Fase 6 e projetos serão ignorados` | Instale o pacote de desenvolvimento do SQLite (`...-sqlite3` / `libsqlite3-dev`) |
| Falha ao baixar Crow/Asio/GoogleTest | Verifique a conexão com a internet (e proxy), ou instale os pacotes via vcpkg |
| `undefined reference to WSAStartup` no Windows | Compile com CMake (já liga `ws2_32` e `mswsock`), não direto pelo `g++` |
| Preset `asan` não aparece | Ele só existe em Linux e macOS |
| Porta em uso ao subir a API | Defina outra com `PORT=3000` |

## Outras opções de configuração

| Opção CMake | Padrão | Efeito |
|---|---|---|
| `CLEARNING_BUILD_TESTS` | `ON` | Compila os testes (baixa o GoogleTest) |
| `CLEARNING_BUILD_BACKEND` | `ON` | Compila a Fase 6 e os projetos |
| `CLEARNING_WARNINGS_AS_ERRORS` | `OFF` | Warnings viram erros (preset `ci`) |
