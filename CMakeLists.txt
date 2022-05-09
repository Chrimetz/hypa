cmake_minimum_required(VERSION 3.21)
project(ptx_parser)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Werror -Wextra)

add_executable(ptx_parser src/ptx_program.h src/ptx_program.cc src/parser_tools.h src/parser_tools.cc src/main.cc)

if(CMAKE_PROJECT_NAME STREQUAL ptx_parser AND BUILD_TESTS)
    enable_testing()
    add_executable(test_ptx_parser src/ptx_program.h src/ptx_program.cc src/parser_tools.h src/parser_tools.cc test/main_test.cc)

    add_test(NAME IsComment
            COMMAND test_ptx_parser 0
            WORKING_DIRECTORY ${PROJECT_BINARY_DIR})

    add_test(NAME Trim
            COMMAND test_ptx_parser 1
            WORKING_DIRECTORY ${PROJECT_BINARY_DIR})
endif()

