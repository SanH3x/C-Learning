cmake_minimum_required(VERSION 3.25)

project(CLearning
    VERSION 1.0.0
    DESCRIPTION "Trilha de estudo em C++ para back-end e data science"
    LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

option(CLEARNING_BUILD_TESTS "Compila os testes unitários (GoogleTest)" ON)
option(CLEARNING_BUILD_BACKEND
       "Compila a Fase 6 e os projetos (requer SQLite3; baixa Crow e Asio)" ON)

include(ProjectOptions)

# Todos os executáveis (exemplos e testes) ficam em build/<preset>/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

if(CLEARNING_BUILD_TESTS)
    enable_testing()
    include(FetchGoogleTest)
endif()

# O back-end depende de SQLite3 instalado no sistema. Se não existir, o restante
# do repositório continua compilando normalmente.
set(CLEARNING_WITH_BACKEND OFF)
if(CLEARNING_BUILD_BACKEND)
    find_package(SQLite3)
    if(SQLite3_FOUND)
        set(CLEARNING_WITH_BACKEND ON)
    else()
        message(WARNING "SQLite3 não encontrado: Fase 6 e projetos serão ignorados. "
                        "Veja docs/SETUP.md para instalar as dependências.")
    endif()
endif()

add_subdirectory(phases)

if(CLEARNING_WITH_BACKEND)
    add_subdirectory(projects)
endif()
