# Biblioteca somente com cabeçalhos (templates)
add_library(repository INTERFACE)
target_include_directories(repository INTERFACE include)
target_compile_features(repository INTERFACE cxx_std_17)

clearning_add_executable(p03_repository src/main.cpp)
target_link_libraries(p03_repository PRIVATE repository)

if(CLEARNING_BUILD_TESTS)
    clearning_add_test(repository_test tests/repository_test.cpp LIBS repository)
endif()
