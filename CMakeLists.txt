cmake_minimum_required(VERSION 3.10)
project(BinomialHeapCourse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

# 演示 / 交互程序
add_executable(binheap src/main.cpp)

# 单元测试
add_executable(test_binomial_heap tests/test_binomial_heap.cpp)

enable_testing()
add_test(NAME test_binomial_heap COMMAND test_binomial_heap)