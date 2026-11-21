cmake_minimum_required(VERSION 3.11)
project(HashTableAssignment LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TableTest source/TableTest.cpp)
target_include_directories(TableTest PRIVATE include)

enable_testing()
add_test(NAME HashTableTests COMMAND TableTest)
