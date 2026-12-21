cmake_minimum_required(VERSION 3.20)

project(RedditChatter VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(chatbot_core 
    "src/tokenizer.cpp"
    "src/dataset.cpp"
    "src/matrix.cpp"
    "src/embedding.cpp"
    "src/linear.cpp"
)

target_include_directories(chatbot_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(RedditChatter
    "src/main.cpp"
)

target_link_libraries(RedditChatter PRIVATE chatbot_core)

foreach(target chatbot_core RedditChatter)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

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

include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # needed for MSVC
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(chatbot_tests 
    "tests/tokenizer_tests.cpp"
    "tests/dataset_tests.cpp"
    "tests/math_tests.cpp"
    "tests/matrix_tests.cpp"
    "tests/embedding_tests.cpp"
    "tests/linear_tests.cpp"
)
target_link_libraries(chatbot_tests PRIVATE chatbot_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(chatbot_tests)