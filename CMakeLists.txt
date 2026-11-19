cmake_minimum_required(VERSION 3.16)
project(bminor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Warnings that help catch real bugs without being noisy across compilers.
if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(bminor_lib
  src/common/diagnostics.cpp
  src/lexer/token.cpp
  src/lexer/keyword_table.cpp
  src/lexer/lexer.cpp
  src/ast/ast_dump.cpp
  src/parser/parser.cpp
)

target_include_directories(bminor_lib PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(bminor src/cli/main.cpp)
target_link_libraries(bminor PRIVATE bminor_lib)

enable_testing()

add_executable(lexer_tests tests/runner/lexer_tests.cpp)
target_link_libraries(lexer_tests PRIVATE bminor_lib)
add_test(NAME lexer_tests COMMAND lexer_tests)

add_executable(parser_tests tests/runner/parser_tests.cpp)
target_link_libraries(parser_tests PRIVATE bminor_lib)
add_test(NAME parser_tests COMMAND parser_tests)
