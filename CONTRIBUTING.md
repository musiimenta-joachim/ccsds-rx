# Contributing

## Ground rules

- Keep changes small and focused. One milestone or one fix per pull request.
- Do not implement protocol logic outside the current milestone.
- Keep the public API in `include/ccsds_rx.h` stable unless a change is agreed and documented.
- No dynamic allocation (`malloc`/`free`) in library code.
- No mutable global state.
- Parse wire formats with shifts/masks only (no bit-fields, no struct casts).

## Build and test

```sh
cmake -S . -B build -DCMAKE_C_COMPILER=clang
cmake --build build
ctest --test-dir build --output-on-failure
```

## Enabling milestone tests

Milestone tests are compiled but marked `DISABLED` in CTest until implemented. When you complete a milestone:

1. Implement the required behaviour.
2. Remove the corresponding `set_tests_properties(... PROPERTIES DISABLED TRUE)` line in `tests/CMakeLists.txt`.
3. Run all tests locally (including with sanitizers).
4. Update docs if behaviour/limits changed.

## Style

- C11, formatted with `clang-format` (see `.clang-format`).
- Warnings are errors in CI (`-Wall -Wextra -Wpedantic -Werror`).
- Prefer explicit, readable code over cleverness.

## Pull request checklist

- [ ] Builds with GCC and Clang.
- [ ] Tests pass (`ctest --output-on-failure`).
- [ ] New/changed behaviour has tests.
- [ ] No sanitizer findings.
- [ ] Docs updated (`docs/protocol.md`, `docs/architecture.md`, or `docs/decisions.md` as needed).
- [ ] No unrelated changes.
