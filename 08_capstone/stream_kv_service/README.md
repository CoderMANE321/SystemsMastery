# stream_kv_service (Boss Battle)

This capstone combines:
- **Networking shape**: text command protocol (`PING`, `SET`, `GET`)
- **Concurrency**: async task dispatch via your thread pool
- **Storage**: WAL-backed key-value persistence and recovery

## Command protocol
- `PING` -> `PONG`
- `SET <key> <value>` -> `OK`
- `GET <key>` -> `VALUE <value>` or `NOT_FOUND`

## What to improve next
- Add a real TCP front-end that reads lines and passes commands to `submit`.
- Add structured command parser + response codes.
- Add snapshotting/compaction to control WAL growth.
- Add load tests and p95/p99 latency checks.
