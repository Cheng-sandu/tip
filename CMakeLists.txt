cmake_minimum_required(VERSION 3.16)
project(sqlcsv VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(sqlcsv_core STATIC
    src/utils.cpp
    src/csv.cpp
    src/query.cpp
    src/aggregate.cpp
    src/engine.cpp
    src/printer.cpp
)
target_include_directories(sqlcsv_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(sqlcsv src/main.cpp)
target_link_libraries(sqlcsv PRIVATE sqlcsv_core)

option(SQLCSV_BUILD_TESTS "Build tests" ON)
if(SQLCSV_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
