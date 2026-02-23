add_library(tcp_server_lib src/tcp_server.cpp)
target_include_directories(tcp_server_lib PUBLIC include)

add_executable(tcp_server_tests tests/tcp_server_tests.cpp)
target_link_libraries(tcp_server_tests PRIVATE tcp_server_lib)
add_test(NAME tcp_server_tests COMMAND tcp_server_tests)
