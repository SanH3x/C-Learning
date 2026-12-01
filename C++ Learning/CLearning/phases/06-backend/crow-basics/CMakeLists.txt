include(FetchCrow)

clearning_add_executable(p06_crow_basics src/main.cpp)
target_link_libraries(p06_crow_basics PRIVATE Crow::Crow clearning::crow_compat)

if(WIN32)
    target_link_libraries(p06_crow_basics PRIVATE ws2_32 mswsock)
    target_compile_definitions(p06_crow_basics PRIVATE _WIN32_WINNT=0x0A00)
endif()
