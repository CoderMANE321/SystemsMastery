add_library(tokenizer_lib src/tokenizer.cpp)
target_include_directories(tokenizer_lib PUBLIC include)

add_executable(tokenizer_tests tests/tokenizer_tests.cpp)
target_link_libraries(tokenizer_tests PRIVATE tokenizer_lib)
add_test(NAME tokenizer_tests COMMAND tokenizer_tests)
