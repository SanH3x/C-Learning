add_library(weighted_average STATIC src/weighted_average.cpp)
target_include_directories(weighted_average PUBLIC include)
target_link_libraries(weighted_average PRIVATE clearning::options)

clearning_add_executable(p01_weighted_average src/main.cpp)
target_link_libraries(p01_weighted_average PRIVATE weighted_average)

if(CLEARNING_BUILD_TESTS)
    clearning_add_test(weighted_average_test tests/weighted_average_test.cpp LIBS weighted_average)
endif()
