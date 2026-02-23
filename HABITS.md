# Engineering Habits To Practice

## Every coding session
- Start with a target behavior and test case.
- Write down invariants before implementing.
- Keep changes small enough to explain in 2-3 minutes.
- End by recording one lesson learned.

## Every week
- Do one deep debug session on a failing or flaky behavior.
- Do one performance session with measurement only.
- Do one cleanup/refactor session with no new features.

## Habits for systems work
- Prefer explicit ownership over implicit sharing.
- Treat concurrency as a correctness problem first, throughput second.
- Assume failures will happen: test crashes, restarts, malformed input.
- Avoid "probably faster" claims without benchmarks.

## PR checklist (for yourself)
- What are the complexity and memory costs?
- Which failure modes were tested?
- What are the assumptions and how could they break?
- What metric proves this change is better?
