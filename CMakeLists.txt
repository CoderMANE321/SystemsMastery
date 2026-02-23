cmake_minimum_required(VERSION 3.20)
project(SystemsMastery VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_subdirectory(01_memory/custom_vector)
add_subdirectory(01_memory/custom_string)
add_subdirectory(01_memory/arena_allocator)

add_subdirectory(02_data_structures/hash_map)
add_subdirectory(02_data_structures/lru_cache)
add_subdirectory(02_data_structures/b_tree)

add_subdirectory(03_networking/tcp_server)
add_subdirectory(03_networking/http_server)

add_subdirectory(04_concurrency/thread_pool)
add_subdirectory(04_concurrency/mutex_vs_spinlock)
add_subdirectory(04_concurrency/lock_free_queue)

add_subdirectory(05_storage/mini_kv_store)
add_subdirectory(05_storage/write_ahead_log)

add_subdirectory(06_compiler/tokenizer)
add_subdirectory(06_compiler/parser)
add_subdirectory(06_compiler/bytecode_vm)

add_subdirectory(07_performance/cache_benchmark)
add_subdirectory(07_performance/memory_profiler)

add_subdirectory(08_capstone/stream_kv_service)
