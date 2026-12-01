add_library(buffer STATIC src/buffer.cpp)
target_include_directories(buffer PUBLIC include)
target_link_libraries(buffer PRIVATE clearning::options)

clearning_add_executable(p02_buffer src/main.cpp)
target_link_libraries(p02_buffer PRIVATE buffer)

if(CLEARNING_BUILD_TESTS)
    clearning_add_test(buffer_test tests/buffer_test.cpp LIBS buffer)
endif()
