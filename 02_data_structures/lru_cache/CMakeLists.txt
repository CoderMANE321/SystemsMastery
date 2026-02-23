add_library(lru_cache_lib src/lru_cache.cpp)
target_include_directories(lru_cache_lib PUBLIC include)

add_executable(lru_cache_tests tests/lru_cache_tests.cpp)
target_link_libraries(lru_cache_tests PRIVATE lru_cache_lib)
add_test(NAME lru_cache_tests COMMAND lru_cache_tests)
