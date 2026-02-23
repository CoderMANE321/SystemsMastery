add_library(b_tree_lib src/b_tree.cpp)
target_include_directories(b_tree_lib PUBLIC include)

add_executable(b_tree_tests tests/b_tree_tests.cpp)
target_link_libraries(b_tree_tests PRIVATE b_tree_lib)
add_test(NAME b_tree_tests COMMAND b_tree_tests)
