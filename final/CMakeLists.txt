cmake_minimum_required(VERSION 4.0)
project(final)

set(CMAKE_CXX_STANDARD 20)

find_package(Catch2 3 REQUIRED)

add_executable(final
        main.cpp
        FrequencyTracker.cpp
        FrequencyNode.cpp
        AVLFrequencyTracker.cpp
        SplayFrequencyTracker.cpp
)

target_compile_definitions(final PRIVATE CATCH_CONFIG_ENABLE_BENCHMARKING)
target_link_libraries(final PRIVATE Catch2::Catch2WithMain)
