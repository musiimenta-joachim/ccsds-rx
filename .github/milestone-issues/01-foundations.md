# Milestone 1: Foundations

## Goal
Implement CRC-16 and both primary header parsers so the provided vectors pass.

## Scope
- `src/crc.c`: implement `ccsds_rx_crc16()` (CRC-16/CCITT-FALSE, poly 0x1021, init 0xFFFF, no reflection, no final XOR).
- `src/frame.c`: implement TM primary header parsing (`ccsds_rx_tm_parse_primary`).
- `src/reassembly.c` (or packet parse location): implement Space Packet primary header parsing (`ccsds_rx_space_packet_parse_primary`).
- Use shifts/masks only. No bit-fields, no struct casts.

## Acceptance criteria
- [ ] `tests/vectors/test_crc_vectors.c` passes (ASCII `123456789` => `0x29B1`).
- [ ] `tests/vectors/test_tm_header.c` passes for vector `04 22 00 05 18 00`.
- [ ] `tests/vectors/test_space_packet.c` passes for vector `00 64 C0 01 00 03 DE AD BE EF`.
- [ ] Disabled test properties removed for the three milestone-1 tests in `tests/CMakeLists.txt`.
- [ ] No sanitizer errors.

## Notes
- Confirm field layouts against CCSDS 132.0-B-3 and 133.0-B-2 (see `docs/protocol.md`).
- Keep parsing functions internal; public API remains stable.
