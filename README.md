# ccsds-rx

`ccsds-rx` is a small C11 library for receiving CCSDS TM Transfer Frames and reassembling Space Packets per virtual channel.

It is designed for a narrow, explicit scope: whole, already-synchronised, fixed-length TM frames for one spacecraft ID. The core question is: **after a link fault, what can the receiver still trust?**

## Status

This repository is a learning-oriented scaffold. The public API, build system, tests, and documentation skeleton are in place. The parsing, reassembly, and recovery logic are intentionally left as stubs (`CCSDS_RX_ERR_NOT_IMPLEMENTED`) for the developer to implement milestone by milestone.

## Scope

**In scope**

- Whole, already-synchronised, fixed-length TM Transfer Frames (CCSDS 132.0)
- One spacecraft ID
- Up to 8 virtual channels
- Space Packet extraction/reassembly (CCSDS 133.0)
- Strict and salvage recovery modes
- Optional Frame Error Control Field (CRC-16)
- Caller-supplied memory (no `malloc`/`free`)

**Out of scope**

- Radio, frame synchronisation, derandomisation
- Reed-Solomon or other error correction
- AOS / USLP frames
- Encryption, telecommand
- Frame reordering
- Decoding mission-specific payloads
- Graphical displays

## Build

Requirements: CMake (>= 3.16) and a C11 compiler (GCC or Clang).

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

CI builds with GCC and Clang using `-std=c11 -Wall -Wextra -Wpedantic -Werror` and runs tests under AddressSanitizer and UndefinedBehaviorSanitizer.

### Options

| Option | Default | Description |
|---|---:|---|
| `CCSDS_RX_BUILD_TESTS` | ON | Build plain C tests |
| `CCSDS_RX_BUILD_SHARED` | ON | Build shared library |
| `CCSDS_RX_BUILD_EXAMPLES` | ON | Build example program |
| `CCSDS_RX_BUILD_BENCH` | OFF | Build benchmark (Milestone 6) |
| `CCSDS_RX_BUILD_FUZZ` | OFF | Build libFuzzer harness (Milestone 6, Clang) |

## Quick API shape

```c
size_t ccsds_rx_required_size(const ccsds_rx_config_t *cfg);
ccsds_rx_status_t ccsds_rx_init(void *mem, size_t mem_size,
                                const ccsds_rx_config_t *cfg,
                                ccsds_rx_t **out);
ccsds_rx_status_t ccsds_rx_push_frame(ccsds_rx_t *rx,
                                      const uint8_t *frame, size_t len);
ccsds_rx_status_t ccsds_rx_flush(ccsds_rx_t *rx);
void ccsds_rx_reset(ccsds_rx_t *rx);
```

See `include/ccsds_rx.h` for the full API and `examples/example.c` for usage.

## Milestones

1. Foundations: CRC and both header parsers pass vectors.
2. One channel: strict reassembly, including split headers and multiple packets per frame.
3. Faults: gaps, duplicates, boundary mismatches and size limits.
4. Multiple channels: independent state and events.
5. Salvage mode: fragments delivered and clearly marked.
6. Hardening: fault injection, fuzzing and benchmarks.
7. Integration: API documentation and an example program outside the library.

Milestone tests are present but disabled in CTest until implemented. Enable them by removing the `DISABLED` property in `tests/CMakeLists.txt` as work proceeds.

## Known limits (design)

- Losing exactly 256 frames on a virtual channel leaves the VC frame counter looking continuous. Boundary checks catch some cases, not all. Per-APID sequence count checking is an optional extension.
- No frame reordering.
- No error correction (FECF detects; it does not correct).

## Documentation

- `docs/protocol.md` — protocol reference and verification notes
- `docs/architecture.md` — module responsibilities and data flow
- `docs/decisions.md` — design decisions

## Licence

No licence has been selected yet. The repository owner should choose a licence before making the repository public.

## References

- CCSDS 132.0-B-3, TM Space Data Link Protocol (Blue Book, October 2021)
- CCSDS 133.0-B-2, Space Packet Protocol (Blue Book)
