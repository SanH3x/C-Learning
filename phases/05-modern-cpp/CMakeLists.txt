find_package(Threads REQUIRED)

clearning_add_examples(p05
    examples/optional_and_lambda.cpp
    examples/async_orders.cpp)

target_link_libraries(p05_async_orders PRIVATE Threads::Threads)
