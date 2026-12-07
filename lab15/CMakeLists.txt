cmake_minimum_required(VERSION 4.0)
project(lab15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)
find_package(Catch2 3 REQUIRED)

add_executable(lab15 main.cpp)
target_link_libraries(lab15 PRIVATE Catch2::Catch2WithMain)
add_test(NAME lab15 COMMAND lab15 "[dijkstra]")

add_custom_target(benchmark
    COMMAND $<TARGET_FILE:lab15>
        "[benchmark]"
    DEPENDS lab15
    USES_TERMINAL
)
