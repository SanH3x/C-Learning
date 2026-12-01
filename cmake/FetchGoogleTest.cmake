# GoogleTest: usa a versão instalada no sistema (vcpkg, pacman, apt) se existir;
# caso contrário baixa uma versão fixa e verificada por hash.
include_guard(GLOBAL)
include(FetchContent)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
    URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM
    FIND_PACKAGE_ARGS NAMES GTest)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

# clearning_add_test(<alvo> <fontes...> [LIBS <bibliotecas...>])
function(clearning_add_test target)
    cmake_parse_arguments(ARG "" "" "LIBS" ${ARGN})
    add_executable(${target} ${ARG_UNPARSED_ARGUMENTS})
    target_link_libraries(${target} PRIVATE clearning::options ${ARG_LIBS} GTest::gtest_main)
    gtest_discover_tests(${target})
endfunction()
