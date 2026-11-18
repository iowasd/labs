cmake_minimum_required(VERSION 3.16)
project(Lab3Structures CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_COVERAGE "Сборка с инструментированием покрытия (gcov)" OFF)
option(ENABLE_CLANG_TIDY "Запускать clang-tidy при сборке" OFF)

if(ENABLE_CLANG_TIDY)
    set(CMAKE_CXX_CLANG_TIDY clang-tidy)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -Wshadow)

# Библиотека структур данных: используется тестами, бенчмарком и демо
add_library(structures
    src/array.cpp
    src/avl_tree.cpp
    src/binary_io.cpp
    src/chain_hash_table.cpp
    src/cuckoo_hash_table.cpp
    src/dlist.cpp
    src/flist.cpp
    src/hash_table.cpp
    src/queue.cpp
    src/stack.cpp
)
target_include_directories(structures PUBLIC include)

if(ENABLE_COVERAGE)
    target_compile_options(structures PUBLIC --coverage -O0 -g)
    target_link_options(structures PUBLIC --coverage)
endif()

# Демонстрационная программа
add_executable(demo demo/main.cpp)
target_link_libraries(demo structures)

# Отдельная демонстрационная программа для каждой структуры: demo_array, demo_flist и т. д.
foreach(name array flist dlist stack queue chain cuckoo avl)
    add_executable(demo_${name} demo/demo_${name}.cpp)
    target_link_libraries(demo_${name} structures)
endforeach()

file(GLOB TEST_SOURCES tests/*.cpp)

enable_testing()

find_package(GTest REQUIRED)
add_executable(tests ${TEST_SOURCES})
target_link_libraries(tests structures GTest::gtest GTest::gtest_main)
add_test(NAME gtest COMMAND tests)

find_package(benchmark REQUIRED)
add_executable(bench_structures bench/bench_structures.cpp)
target_link_libraries(bench_structures structures benchmark::benchmark)

# HTML-отчёт о покрытии: make coverage после сборки с -DENABLE_COVERAGE=ON
find_program(GCOVR gcovr)
if(GCOVR)
    add_custom_target(coverage
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/coverage
        COMMAND find ${CMAKE_BINARY_DIR} -name "*.gcda" -delete
        COMMAND tests
        COMMAND ${GCOVR} --root ${CMAKE_SOURCE_DIR} --filter ${CMAKE_SOURCE_DIR}/src/
                --html-details ${CMAKE_BINARY_DIR}/coverage/index.html
                --txt --print-summary --gcov-ignore-errors=no_working_dir_found
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        DEPENDS tests
    )
endif()
