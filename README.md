# SystemsMastery

A long-horizon C++ systems engineering dojo with progressive projects, no third-party libraries, and tests for every module.

## Why this roadmap fits your background
You already have 3 years in data + app engineering, so this repo focuses on internals you probably use every day but rarely build from scratch:
- memory control and ownership semantics
- data structures under real performance constraints
- sockets, protocols, and server behavior
- synchronization, lock-free tradeoffs, and contention
- storage durability basics (WAL + KV)
- language tooling (tokenizer -> parser -> VM)
- benchmarking and profiling discipline

## Build & test
```bash
cd SystemsMastery
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Core docs
- Runbook: `RUNBOOK.md`
- 1-5 year milestone plan: `ROADMAP.md`
- Progress scorecard: `PROGRESS.md`
- Deliberate engineering habits: `HABITS.md`
- Boss battle capstone: `08_capstone/stream_kv_service/README.md`

## How to use this repo
Each module has:
- a reference implementation in `src/` + `include/`
- a test executable in `tests/`
- a `README.md` with challenge extensions

### Difficulty levels
- Level 1: Make tests pass and explain invariants.
- Level 2: Improve algorithmic complexity and memory behavior.
- Level 3: Harden with edge cases/fault injection.
- Level 4: Measure + optimize with benchmark targets.
- Level 5: Productionize APIs and error handling.

## 1-5 year progression (flexible)
- Months 1-3: `01_memory`, `02_data_structures`
- Months 3-6: `03_networking`, `04_concurrency`
- Months 6-9: `05_storage`
- Months 9-12: `06_compiler`
- Year 2+: Deep optimization + redesign cycles from `07_performance`

## Engineering habits to practice
- Always articulate big-O and memory complexity in PR notes.
- Write failure-oriented tests first for new features.
- Benchmark before and after every optimization.
- Keep APIs small, explicit, and exception-safe.
- Prefer deterministic tests for concurrency and storage.

## Suggested weekly cadence
- 3 sessions/week x 90 minutes
- Session A: Implement
- Session B: Test + break it
- Session C: Benchmark + write learning notes
