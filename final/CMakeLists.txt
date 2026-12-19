cmake_minimum_required(VERSION 4.0)
project(final)

set(CMAKE_CXX_STANDARD 20)

find_package(Catch2 3 REQUIRED)

add_executable(final
        main.cpp
        FrequencyTracker.cpp
        FrequencyNode.cpp
        FrequencyDataset.cpp
        AVLFrequencyTracker.cpp
        SplayFrequencyTracker.cpp
)

get_target_property(CATCH2_INCLUDE_DIRS Catch2::Catch2 INTERFACE_INCLUDE_DIRECTORIES)
target_include_directories(final BEFORE PRIVATE ${CATCH2_INCLUDE_DIRS})
target_link_libraries(final PRIVATE Catch2::Catch2WithMain)
