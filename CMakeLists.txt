cmake_minimum_required(VERSION 3.10)
project(hyperparal)

find_package(OpenMP REQUIRED)

add_executable(hyperparal src/main.cpp)
target_link_libraries(hyperparal OpenMP::OpenMP_CXX)

add_executable(task1 src/task1.cpp)

add_executable(task2 src/task2.cpp)

add_executable(task3 src/task3.cpp)
target_link_libraries(task3 OpenMP::OpenMP_CXX)

add_executable(task4 src/task4.cpp)
target_link_libraries(task4 OpenMP::OpenMP_CXX)
