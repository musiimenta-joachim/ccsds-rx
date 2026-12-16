# Architecture

## Goal

Accept whole, synchronised, fixed-length TM Transfer Frames, reassemble Space Packets per virtual channel, recover from faults under fixed memory limits, and report what happened.

## Data flow

1. `ccsds_rx_push_frame()` receives one complete frame.
2. **Frame validation** (`frame` + `crc`): check length, then FECF (if configured). On failure emit an event and change no channel state (VCID is not trusted).
3. **Header parse** (`frame`): validate version, spacecraft ID, sync/segment rules, locate data field (secondary header / OCF / FECF offsets).
4. **Channel selection** (`channel`): pick per-VC state; compute counter delta `(current - previous) & 0xFF`.
   - `1`: normal
   - `0`: suspected duplicate, ignore frame (emit event)
   - other: discontinuity, apply recovery policy
   - first frame on a channel sets baseline
5. **Reassembly** (`reassembly`): use FHP and channel state to find packet boundaries.
   - FHP `0x7FE`: idle data only; update counter, leave partial packet unchanged
   - FHP `0x7FF`: no packet starts; continue collecting if already collecting
   - FHP in range: first packet header starts at FHP offset in data field
   - handle split headers, multiple packets per frame, packets spanning frames
6. **Recovery** (`recovery`): on boundary mismatch / invalid header / discontinuity / oversize, apply strict or salvage policy.
7. **Events** (`events`): emit structured events for every fault and recovery action.
8. **Packet callback**: deliver complete (or salvaged, clearly marked) packet views.

## Modules

| Module | Responsibility | Key TODOs |
|---|---|---|
| `src/crc.c` | Frame Error Control Field CRC-16/CCITT-FALSE | M1: implement `ccsds_rx_crc16` |
| `src/frame.c` | TM primary header parsing, validation, data-field location | M1: parse/validate; M2+: data field bounds |
| `src/channel.c` | Per-channel state and counter checks | M2: baseline/count; M3: gap/duplicate; M4: independence |
| `src/reassembly.c` | Packet boundary handling and buffering | M1: packet header parse; M2: FHP/state machine; M3: oversize |
| `src/recovery.c` | Strict/salvage policy | M3: strict; M5: salvage |
| `src/events.c` | Event construction and callback dispatch | M3: populate and emit |
| `src/ccsds_rx.c` | Public API, config validation, memory layout, orchestration | M1+: required_size/init/push/flush/reset |

## Channel states

| State | Meaning |
|---|---|
| `Searching` | No trusted packet boundary |
| `Ready` | At a boundary, expecting next packet header |
| `Collecting header` | Fewer than 6 header bytes held |
| `Collecting body` | Packet length known, waiting for remaining data |
| `Skipping` | Passing over an oversized packet without storing |

State transitions are driven by FHP, bytes available, parsed packet length, and faults. The developer should document the final transition table here when implemented.

## Memory model

- The caller supplies memory. The library never calls `malloc` or `free`.
- `ccsds_rx_required_size()` computes the required bytes for a configuration.
- `ccsds_rx_init()` validates config, checks size/alignment, and places the instance and per-channel buffers in the provided block.
- All buffers have fixed capacity derived from configuration (`max_packet_size`, enabled channels, frame length).

*TODO (M1/M2): document the exact memory layout (instance header + per-channel control + per-channel packet buffer).*

## Event model

Events are reported through the optional `on_event` callback.

| Event | When | Channel trusted? |
|---|---|---|
| `CHECKSUM_FAILURE` | FECF mismatch | No (frame not trusted) |
| `INVALID_FRAME` | malformed/length/header invalid | Depends (usually no) |
| `UNSUPPORTED_FRAME` | valid but out of scope (e.g. sync flag 1) | Depends |
| `FRAME_DISCONTINUITY` | VC counter delta not 0 or 1 | Yes |
| `DUPLICATE_FRAME` | VC counter delta is 0 | Yes |
| `BOUNDARY_MISMATCH` | FHP disagrees with bytes still needed | Yes |
| `INVALID_PACKET_HEADER` | packet header fails validation | Yes |
| `PACKET_DISCARDED` | unfinished packet discarded (strict/fault) | Yes |
| `FRAGMENT_SALVAGED` | leading bytes delivered incomplete (salvage) | Yes |
| `PACKET_TOO_LARGE` | packet exceeds configured max | Yes |
| `SYNC_REGAINED` | reassembly returned to a trusted boundary | Yes |

*TODO (M3): define stable `action` codes and document them here.*

## Recovery policies

- **Strict (default):** discard an unfinished packet on fault. Emit event. Resume at next trusted boundary.
- **Salvage:** deliver continuous leading bytes as an incomplete fragment (`complete == 0`), then resume. Never fill gaps, never join data across a fault, never mark a fragment complete.

## Threading and ownership

- One thread per instance. No mutable global state.
- Input frame bytes are read during `push_frame()`; the library does not retain the frame pointer.
- Packet/event view pointers are valid only during the callback.
- Calling back into the same instance from a callback is not allowed.

## Error handling rules

- Check length, then checksum. On checksum failure: emit event, change no channel state.
- Validate before mutating state.
- Never deliver an incomplete packet as complete.
- Never store bytes past `max_packet_size`; count/skip and emit `PACKET_TOO_LARGE`.
