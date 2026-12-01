cmake_minimum_required(VERSION 3.25)

# Permite compilar este projeto isoladamente (cmake -S projects/tasks-api -B build)
# ou como parte do repositório (add_subdirectory a partir da raiz).
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(tasks_api VERSION 1.0.0 LANGUAGES CXX)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake")
    option(CLEARNING_BUILD_TESTS "Compila os testes unitários (GoogleTest)" ON)
    include(ProjectOptions)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
    if(CLEARNING_BUILD_TESTS)
        enable_testing()
        include(FetchGoogleTest)
    endif()
    find_package(SQLite3 REQUIRED)
endif()

include(FetchCrow)

# CMake >= 4.3 renomeou o alvo para SQLite3::SQLite3 (o nome antigo ficou obsoleto).
if(TARGET SQLite3::SQLite3)
    set(TASKS_SQLITE_TARGET SQLite3::SQLite3)
else()
    set(TASKS_SQLITE_TARGET SQLite::SQLite3)
endif()

# --- Camada de dados (sem dependência de HTTP) ------------------------------
add_library(tasks_core STATIC src/database.cpp src/config.cpp)
add_library(tasks::core ALIAS tasks_core)
target_include_directories(tasks_core PUBLIC include)
target_link_libraries(tasks_core PUBLIC ${TASKS_SQLITE_TARGET} PRIVATE clearning::options)

# --- Camada HTTP: validação e rotas ------------------------------------------
add_library(tasks_http STATIC src/validation.cpp src/routes.cpp)
add_library(tasks::http ALIAS tasks_http)
target_link_libraries(tasks_http PUBLIC tasks::core Crow::Crow clearning::crow_compat Threads::Threads
                      PRIVATE clearning::options)
if(WIN32)
    target_link_libraries(tasks_http PUBLIC ws2_32 mswsock)
    target_compile_definitions(tasks_http PUBLIC _WIN32_WINNT=0x0A00)
endif()

# --- Executável --------------------------------------------------------------
clearning_add_executable(tasks_api src/main.cpp)
target_link_libraries(tasks_api PRIVATE tasks::http)

# --- Testes ------------------------------------------------------------------
if(CLEARNING_BUILD_TESTS)
    clearning_add_test(tasks_tests
        tests/config_test.cpp
        tests/database_test.cpp
        tests/validation_test.cpp
        tests/routes_test.cpp
        LIBS tasks::http)
endif()
