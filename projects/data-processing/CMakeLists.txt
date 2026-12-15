cmake_minimum_required(VERSION 3.15)
project(data_processing_api LANGUAGES CXX)

# std::expected exige C++23 (GCC 12+, MSVC 17.6+).
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------
# Localiza a pasta third_party (com crow/include e asio/include).
# 1) Se voce passar -DTHIRD_PARTY_DIR=... no cmake, usa esse caminho.
# 2) Senao, procura subindo ate 6 niveis a partir do projeto.
# ---------------------------------------------------------------
set(THIRD_PARTY_DIR "" CACHE PATH "Caminho da pasta third_party (contem crow/ e asio/)")

if(NOT THIRD_PARTY_DIR)
    set(_pasta_atual "${CMAKE_SOURCE_DIR}")
    foreach(_nivel RANGE 6)
        if(EXISTS "${_pasta_atual}/third_party/crow/include/crow.h")
            set(THIRD_PARTY_DIR "${_pasta_atual}/third_party" CACHE PATH "" FORCE)
            break()
        endif()
        get_filename_component(_pasta_atual "${_pasta_atual}" DIRECTORY)
    endforeach()
endif()

if(NOT THIRD_PARTY_DIR OR NOT EXISTS "${THIRD_PARTY_DIR}/crow/include/crow.h")
    message(FATAL_ERROR
        "third_party nao encontrado. Passe o caminho manualmente:\n"
        "  cmake -S . -B build -DTHIRD_PARTY_DIR=\"C:/caminho/para/third_party\"")
endif()

message(STATUS "Usando third_party em: ${THIRD_PARTY_DIR}")

# libpqxx precisa linkar contra a libpq, por isso vem do vcpkg.
find_package(libpqxx CONFIG REQUIRED)
find_package(Threads REQUIRED)

add_executable(data_processing_api src/main.cpp)

target_include_directories(data_processing_api PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${THIRD_PARTY_DIR}/crow/include
    ${THIRD_PARTY_DIR}/asio/include
)

# Crow usa o Asio standalone (sem Boost)
target_compile_definitions(data_processing_api PRIVATE ASIO_STANDALONE)

target_link_libraries(data_processing_api PRIVATE
    libpqxx::pqxx
    Threads::Threads
)

if(WIN32)
    target_link_libraries(data_processing_api PRIVATE ws2_32 mswsock)
endif()
