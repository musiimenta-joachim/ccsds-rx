# Milestone 2: One channel, strict reassembly

## Goal
Reassemble Space Packets from a single virtual channel in strict mode.

## Scope
- Implement `ccsds_rx_required_size()`, `ccsds_rx_init()`, `ccsds_rx_push_frame()` (minimal path), `ccsds_rx_flush()`, `ccsds_rx_reset()`.
- Implement per-channel state machine: Searching, Ready, Collecting header, Collecting body.
- Handle FHP, idle packets (APID 0x7FF), idle-data frames (FHP 0x7FE), no-start frames (FHP 0x7FF).
- Support split headers and multiple packets per frame.
- Support packets spanning many frames.

## Acceptance criteria
- [ ] `tests/unit/test_reassembly_basic.c` covers complete, split-header, multi-packet, spanning, idle-packet, and idle-data cases.
- [ ] Disabled test property removed for `test_reassembly_basic`.
- [ ] Output packets are byte-for-byte correct and marked complete only when fully received.
- [ ] No dynamic allocation; memory within `ccsds_rx_required_size()`.
- [ ] No sanitizer errors.

## Notes
- Callbacks receive pointers valid only during the callback.
- Do not call back into the same instance from a callback.
