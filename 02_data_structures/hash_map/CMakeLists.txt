add_library(hash_map_lib src/hash_map.cpp)
target_include_directories(hash_map_lib PUBLIC include)

add_executable(hash_map_tests tests/hash_map_tests.cpp)
target_link_libraries(hash_map_tests PRIVATE hash_map_lib)
add_test(NAME hash_map_tests COMMAND hash_map_tests)
