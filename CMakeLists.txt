cmake_minimum_required(VERSION 3.20)

project(RedditChatter VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(RedditChatter
    "src/main.cpp"
    "src/tokenizer.cpp"
    "src/dataset.cpp"

    "include/math_utils.h"
    "include/tokenizer.h"
    "include/dataset.h" 
    "include/pch.h"  
    "include/optimizer.h")

if(MSVC)
    target_compile_options(RedditChatter PRIVATE /W4)
else()
    # Gegenstück für GCC/Clang
    target_compile_options(RedditChatter PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_include_directories(RedditChatter PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
    add_custom_command(TARGET RedditChatter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/data"
            "$<TARGET_FILE_DIR:RedditChatter>/data"
    )
else()
    message(WARNING "No data/ folder found. Create data/comments.txt before running RedditChatter.")
endif()

option(ENABLE_CLANG_TIDY "Run clang-tidy while building" OFF)
if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
    set_target_properties(RedditChatter PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
endif()