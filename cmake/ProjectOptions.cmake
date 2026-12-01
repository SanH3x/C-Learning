# Opções de compilação compartilhadas por todo o repositório.
include_guard(GLOBAL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # build/<preset>/compile_commands.json (IntelliSense/clangd)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Tipo de build" FORCE)
endif()

option(CLEARNING_WARNINGS_AS_ERRORS "Trata warnings como erros (usado no CI)" OFF)

add_library(clearning_options INTERFACE)
add_library(clearning::options ALIAS clearning_options)
target_compile_features(clearning_options INTERFACE cxx_std_17)

if(MSVC)
    target_compile_options(clearning_options INTERFACE /W4 /permissive- /utf-8)
    if(CLEARNING_WARNINGS_AS_ERRORS)
        target_compile_options(clearning_options INTERFACE /WX)
    endif()
else()
    target_compile_options(clearning_options INTERFACE -Wall -Wextra -Wpedantic)
    if(CLEARNING_WARNINGS_AS_ERRORS)
        target_compile_options(clearning_options INTERFACE -Werror)
    endif()
endif()

# clearning_add_executable(<alvo> <fontes...>)
function(clearning_add_executable target)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE clearning::options)
endfunction()

# clearning_add_examples(<prefixo> <fontes...>)
# Cria um executável por arquivo, nomeado <prefixo>_<nome-do-arquivo>.
function(clearning_add_examples prefix)
    foreach(source IN LISTS ARGN)
        get_filename_component(stem "${source}" NAME_WE)
        clearning_add_executable(${prefix}_${stem} ${source})
    endforeach()
endfunction()
