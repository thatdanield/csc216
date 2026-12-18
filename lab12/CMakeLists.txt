cmake_minimum_required(VERSION 4.0)
project(lab12)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab12 main.cpp TreeMap.cpp)
find_package(Catch2 3 REQUIRED)
target_link_libraries(lab12 PRIVATE Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(lab12)
