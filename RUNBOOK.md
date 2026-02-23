# SystemsMastery Runbook

## Prerequisites
- CMake 3.20+
- A C++20 compiler (AppleClang, Clang, or GCC)

## Build
```bash
cd /Users/deontawilliams/Desktop/Source/Codex/LearningSystems/SystemsMastery
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

## Test
```bash
ctest --test-dir build --output-on-failure
```

## Run one test target
```bash
cd /Users/deontawilliams/Desktop/Source/Codex/LearningSystems/SystemsMastery/build
ctest -R stream_kv_service_tests --output-on-failure
```

## Clean rebuild
```bash
rm -rf /Users/deontawilliams/Desktop/Source/Codex/LearningSystems/SystemsMastery/build
cmake -S /Users/deontawilliams/Desktop/Source/Codex/LearningSystems/SystemsMastery -B /Users/deontawilliams/Desktop/Source/Codex/LearningSystems/SystemsMastery/build
cmake --build /Users/deontawilliams/Desktop/Source/Codex/LearningSystems/SystemsMastery/build -j
```

## Useful variants
Address sanitizer build:
```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address -fno-omit-frame-pointer" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address"
cmake --build build-asan -j
ctest --test-dir build-asan --output-on-failure
```

Thread sanitizer build:
```bash
cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=thread" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=thread"
cmake --build build-tsan -j
ctest --test-dir build-tsan --output-on-failure
```

## Troubleshooting
- Configure fails: verify compiler and CMake versions.
- Random test failure: rerun test in isolation (`ctest -R <name> -VV`).
- Concurrency bugs: prioritize deterministic tests and reduce shared mutable state.

## Recommended references
- [cppreference](https://en.cppreference.com/w/)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [Linux man-pages project](https://man7.org/linux/man-pages/)
- [Architecture of Open Source Applications](https://aosabook.org/en/index.html)
- [Designing Data-Intensive Applications notes](https://dataintensive.net/)
