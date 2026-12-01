# Fase 3 — POO e templates

| Alvo | Fonte | O que demonstra |
|------|-------|-----------------|
| `p03_polymorphism_and_templates` | [`examples/polymorphism_and_templates.cpp`](examples/polymorphism_and_templates.cpp) | Interface abstrata (`Connection`) com implementações simuladas e template de função |
| `p03_repository` | [`repository/`](repository) | Padrão Repository com template: mesma interface, armazenamento em memória ou em arquivo |

## Checkpoint: Repository

```
Repository<T>              (interface abstrata)
├── InMemoryRepository<T>  (std::vector)
└── FileRepository<T>      (uma entidade por linha, via operator<< e operator>>)
```

O código cliente (`src/main.cpp`) depende apenas de `Repository<Person>&`, então trocar o armazenamento não exige mudar a lógica. `FileRepository` trata arquivo inexistente como repositório vazio, aceita finais de linha do Windows e lança exceção para linha corrompida.

```bash
./build/release/bin/p03_repository people.txt
ctest --preset release -R "Repository|Person"
```
