# Crow (micro-framework HTTP) + Asio standalone. Define o alvo Crow::Crow.
#
# Ordem de busca:
#   1. Crow instalado no sistema (vcpkg, pacman...)          -> find_package(Crow)
#   2. Pasta third_party local (crow.h e asio.hpp)           -> sem internet
#   3. Download com versão fixa e hash verificado            -> FetchContent
#
# Pasta third_party local: procurada em <projeto>/third_party (ex.: projects/tasks-api/third_party),
# <raiz-do-build>/third_party e <raiz-do-repositório>/third_party, com este formato:
#     third_party/crow/include/crow.h       (e a pasta crow/ ao lado)
#     third_party/asio/include/asio.hpp     (e a pasta asio/ ao lado)
# Também é possível apontar manualmente: -DCLEARNING_CROW_INCLUDE_DIR=... -DCLEARNING_ASIO_INCLUDE_DIR=...
#
# Sem include_guard de propósito: alvos IMPORTED são visíveis só no diretório que os criou,
# então cada diretório que inclui este arquivo refaz a busca (é barata).

# Falso positivo do GCC (-Wmaybe-uninitialized) dentro de crow/json.h em builds otimizados.
# Mantém o -Werror para o código do projeto sem quebrar por causa de código de terceiros.
if(NOT TARGET clearning_crow_compat)
    add_library(clearning_crow_compat INTERFACE)
    add_library(clearning::crow_compat ALIAS clearning_crow_compat)
    target_compile_options(clearning_crow_compat INTERFACE
        $<$<CXX_COMPILER_ID:GNU>:-Wno-error=maybe-uninitialized>)
endif()

find_package(Threads REQUIRED)

if(TARGET Crow::Crow)
    return()
endif()

# --- 1. Pacote instalado -----------------------------------------------------
find_package(Crow CONFIG QUIET)
if(Crow_FOUND)
    message(STATUS "Crow encontrado no sistema: ${Crow_DIR}")
    return()
endif()

# --- 2. third_party local ----------------------------------------------------
set(_clearning_tp_roots
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
    "${CMAKE_SOURCE_DIR}/third_party"
    "${CMAKE_CURRENT_LIST_DIR}/../third_party"
    "${CMAKE_CURRENT_LIST_DIR}/../projects/tasks-api/third_party")

set(_clearning_asio_hints "")
foreach(_root IN LISTS _clearning_tp_roots)
    file(GLOB _found "${_root}/asio*/include" "${_root}/asio*/asio/include")
    list(APPEND _clearning_asio_hints ${_found})
endforeach()

find_path(CLEARNING_CROW_INCLUDE_DIR crow.h
    PATHS ${_clearning_tp_roots}
    PATH_SUFFIXES crow/include crow include
    NO_DEFAULT_PATH)

if(CLEARNING_CROW_INCLUDE_DIR)
    # Asio: third_party local, ao lado do crow.h ou instalado no sistema (ex.: pacman -S ...-asio)
    find_path(CLEARNING_ASIO_INCLUDE_DIR asio.hpp
        HINTS ${_clearning_asio_hints} "${CLEARNING_CROW_INCLUDE_DIR}"
        PATHS ${_clearning_tp_roots}
        PATH_SUFFIXES asio/include include)
    if(NOT CLEARNING_ASIO_INCLUDE_DIR)
        # Crow local, Asio ausente: baixa só o Asio.
        include(FetchContent)
        FetchContent_Declare(asio
            URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-38-2.tar.gz
            URL_HASH SHA256=9f2648fa483e58a6bf848d970ee0ea650ca19ed7769dfa520ed4f7b8d27af1db
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
        FetchContent_MakeAvailable(asio)
        set(CLEARNING_ASIO_INCLUDE_DIR "${asio_SOURCE_DIR}/asio/include" CACHE PATH "" FORCE)
    endif()

    message(STATUS "Usando Crow local:  ${CLEARNING_CROW_INCLUDE_DIR}")
    message(STATUS "Usando Asio:        ${CLEARNING_ASIO_INCLUDE_DIR}")

    add_library(Crow::Crow INTERFACE IMPORTED GLOBAL)
    set_target_properties(Crow::Crow PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES
            "${CLEARNING_CROW_INCLUDE_DIR};${CLEARNING_ASIO_INCLUDE_DIR}"
        INTERFACE_COMPILE_DEFINITIONS "ASIO_STANDALONE")
    target_link_libraries(Crow::Crow INTERFACE Threads::Threads)
    return()
endif()

# --- 3. Download -------------------------------------------------------------
include(FetchContent)
message(STATUS "Crow não encontrado (sistema nem third_party); baixando versão fixa (Crow 1.3.5 + Asio 1.38.2)")

# O repositório do Asio não tem CMakeLists.txt: o FetchContent apenas baixa os fontes.
FetchContent_Declare(asio
    URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-38-2.tar.gz
    URL_HASH SHA256=9f2648fa483e58a6bf848d970ee0ea650ca19ed7769dfa520ed4f7b8d27af1db
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(asio)
set(ASIO_INCLUDE_DIR "${asio_SOURCE_DIR}/asio/include" CACHE PATH "Asio include" FORCE)

set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CROW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(crow
    URL https://github.com/CrowCpp/Crow/archive/refs/tags/v1.3.5.tar.gz
    URL_HASH SHA256=4783bb3522b1de2e6300efd337ac2e234fa8f7fe9853131ee53ee47bf90cf03f
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM)
FetchContent_MakeAvailable(crow)
