cmake_minimum_required(VERSION 3.16)
project(exam_2d_tree LANGUAGES CXX)

add_library(primitives primitives.cpp)
target_compile_features(primitives PUBLIC cxx_std_17)

find_package(Threads REQUIRED)

add_executable(exam_tests tests.cpp)
target_link_libraries(exam_tests PRIVATE primitives Threads::Threads)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/points.txt" "0 0\n2 0\n2 2\n2 0\n")

enable_testing()
add_test(NAME geometry COMMAND exam_tests geometry)
add_test(NAME rbtree COMMAND exam_tests rbtree)
add_test(NAME kdtree COMMAND exam_tests kdtree)
