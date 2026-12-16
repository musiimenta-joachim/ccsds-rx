# Milestone 6: Hardening

## Goal
Prove robustness under faults and measure performance.

## Scope
- Fault injection tests (corruption, drops, duplicates, reordering-within-scope limits as applicable).
- libFuzzer harness (`fuzz/fuzz_frame.c`) built with Clang.
- Benchmarks (`bench/bench_main.c`) reporting throughput, latency per frame, and memory.

## Acceptance criteria
- [ ] Fuzz target builds with Clang (`-DCCSDS_RX_BUILD_FUZZ=ON`).
- [ ] A recorded fuzzing run finishes with no sanitizer errors (document command, duration, corpus).
- [ ] Benchmarks report throughput, latency per frame, and memory, with the test machine stated.
- [ ] Fault injection tests cover the documented fault model.
- [ ] No sanitizer errors in tests.

## Notes
- Do not claim performance without recording the machine, compiler, flags, and dataset.
