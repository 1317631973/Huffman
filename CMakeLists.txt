cmake_minimum_required(VERSION 3.19)
project(huffman_coding_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(huffman_count src/count/main.cpp)
add_executable(huffman_encode src/encode/main.cpp)
add_executable(huffman_decode src/decode/main.cpp)

if(MINGW)
    foreach(target huffman_count huffman_encode huffman_decode)
        target_link_options(${target} PRIVATE -static -static-libgcc -static-libstdc++)
    endforeach()
endif()

enable_testing()
find_package(Python3 COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
    add_test(
        NAME huffman_pipeline
        COMMAND ${Python3_EXECUTABLE}
            ${CMAKE_SOURCE_DIR}/scripts/run_pipeline_test.py
            --source-dir ${CMAKE_SOURCE_DIR}
            --build-dir ${CMAKE_BINARY_DIR}
    )
endif()
