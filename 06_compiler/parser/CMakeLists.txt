add_library(parser_lib src/parser.cpp)
target_include_directories(parser_lib PUBLIC include)
target_link_libraries(parser_lib PUBLIC tokenizer_lib)

add_executable(parser_tests tests/parser_tests.cpp)
target_link_libraries(parser_tests PRIVATE parser_lib)
add_test(NAME parser_tests COMMAND parser_tests)
