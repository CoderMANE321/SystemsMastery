# SystemsMastery Roadmap (1-5 Years)

## How to read this
- Each phase has **deliverables**, **exit criteria**, and **confidence checks**.
- Move forward only when exit criteria are met.

## Phase 1 (Months 0-3): Memory + Data Structures
Focus:
- `01_memory/*`
- `02_data_structures/*`

Deliverables:
- Pass all existing tests.
- Add at least 5 failure-oriented tests per module.
- Write complexity notes (`O(...)`) for each public API.

Exit criteria:
- You can explain allocator alignment, growth factors, collision handling, and tree balancing from memory.
- You can measure and justify one optimization per module.

## Phase 2 (Months 3-6): Networking + Concurrency
Focus:
- `03_networking/*`
- `04_concurrency/*`

Deliverables:
- Add integration tests for request handling under multi-threaded load.
- Add timeout handling and graceful shutdown behavior.

Exit criteria:
- You can reason about race conditions and memory ordering for your queue.
- You can profile contention and choose lock strategy by workload.

## Phase 3 (Months 6-9): Storage
Focus:
- `05_storage/*`

Deliverables:
- Add WAL checksums.
- Add snapshot + replay path and corruption tests.

Exit criteria:
- Crash/restart behavior is deterministic.
- You can describe durability guarantees and their limits.

## Phase 4 (Months 9-12): Language Tooling
Focus:
- `06_compiler/*`

Deliverables:
- Build AST + bytecode compiler flow with diagnostics.
- Add invalid-input test corpus.

Exit criteria:
- You can explain parser precedence and VM stack semantics clearly.

## Phase 5 (Year 2+): Optimization and Redesign
Focus:
- `07_performance/*`
- Refactor earlier modules using benchmark evidence.

Deliverables:
- Maintain benchmark baselines and regression thresholds.
- Run sanitizer + benchmark gates before merges.

Exit criteria:
- Changes are driven by measured bottlenecks, not intuition.

## Boss Battle milestones
Focus:
- `08_capstone/stream_kv_service`

Milestone 1:
- Keep current command protocol and add real TCP loop.

Milestone 2:
- Add snapshotting + WAL compaction.

Milestone 3:
- Add reliability tests with fault injection and latency SLO checks.
