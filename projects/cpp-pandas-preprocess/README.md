# Pré-processamento C++/pybind11 versus Pandas

Projeto reproduzível para comparar uma rotina de pré-processamento numérico escrita em C++17 e exposta ao Python com **pybind11** contra uma implementação equivalente em **Python/Pandas**.

## O que a função faz

Para cada coluna numérica, as duas implementações fazem exatamente as mesmas etapas:

1. calculam os quantis lineares de 1% e 99%;
2. limitam valores fora desse intervalo (remoção de outliers por clipping/winsorização);
3. aplicam normalização min–max para o intervalo `[0, 1]`.

O C++ usa `std::nth_element` para selecionar os elementos necessários ao cálculo de quantil sem ordenar integralmente todas as colunas. A interface recebe uma matriz NumPy `float64` contígua e devolve outra matriz NumPy, evitando conversões por linha.

## Dataset e validade da comparação

O benchmark usa `data/adult.data`, arquivo público do dataset **Adult/Census Income** do UCI Machine Learning Repository. São usadas as seis colunas numéricas `age`, `fnlwgt`, `education_num`, `capital_gain`, `capital_loss` e `hours_per_week`; linhas com valores ausentes são descartadas. O script `scripts/download_dataset.py` baixa o arquivo somente se ele ainda não existir.

O tempo medido é apenas o núcleo da transformação, depois que o DataFrame/matriz já está em memória. Leitura do CSV, conversão inicial e importação do módulo nativo ficam fora da região cronometrada. O benchmark executa aquecimentos e várias repetições, informa mediana e salva os resultados em `results/benchmark.json`.

## Linux/macOS para validação rápida

```bash
cd cpp-pandas-preprocess
python -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python scripts/download_dataset.py
python setup.py build_ext --inplace
pytest -q
python scripts/benchmark.py --repeats 15 --warmups 3
```

## Windows 11 + MSYS2/UCRT64

Abra **MSYS2 UCRT64** (não o shell MSYS comum) e instale o toolchain:

```bash
pacman -Syu
# reabra o terminal se o MSYS2 solicitar
pacman -Su
pacman -S --needed mingw-w64-ucrt-x86_64-python \
  mingw-w64-ucrt-x86_64-python-pip \
  mingw-w64-ucrt-x86_64-gcc
```

Clone/copie este diretório para um caminho acessível pelo MSYS2 e execute:

```bash
cd /c/caminho/para/cpp-pandas-preprocess
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
python scripts/download_dataset.py
python setup.py build_ext --inplace
pytest -q
python scripts/benchmark.py --repeats 15 --warmups 3
```

Se o executável `python` não for o UCRT64, confirme com `which python` e `python -c "import sys; print(sys.executable)"`. O interpretador, `pip`, compilador e bibliotecas NumPy devem pertencer à mesma arquitetura (recomendado: UCRT64 64-bit). Para ambientes em que o pip bloquear a instalação global, use `python -m venv .venv` e ative-o com `source .venv/bin/activate`.

Em Windows nativo, a alternativa é executar os mesmos comandos pelo **MSYS2 UCRT64**, garantindo que o arquivo `.pyd` seja criado no diretório do projeto. Não misture o Python oficial de `python.org` com o Python MinGW do MSYS2 no mesmo ambiente virtual.

Caso tenha virtualizado depois de criar o projeto, ative com source .venv/bin/activate.

## Interpretação do ganho

O ganho é calculado como:

```text
speedup_x = mediana(tempo Pandas) / mediana(tempo C++/pybind11)
```

`speedup_x > 1` significa que o C++ foi mais rápido. O valor depende de CPU, versão do compilador, versão do Pandas/NumPy, frequência dinâmica e carga da máquina; por isso, `results/benchmark.json` é a evidência da máquina em que o comando foi executado. A asserção de equivalência exige erro absoluto máximo de até `1e-12`.

## Estrutura

- `cpp/preprocess.cpp`: implementação C++17 e binding pybind11.
- `python/pandas_preprocess.py`: referência Pandas.
- `scripts/benchmark.py`: mede, valida e salva o resultado.
- `scripts/download_dataset.py`: obtém o dataset UCI.
- `tests/test_equivalence.py`: teste de equivalência numérica.
- `requirements.txt`: dependências Python.
