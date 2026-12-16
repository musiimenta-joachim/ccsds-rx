# Milestone 3: Fault handling

## Goal
Detect and recover from frame/packet faults safely in strict mode.

## Scope
- Checksum failure: emit event, change no channel state.
- Invalid/unsupported frame: validate and reject.
- VC counter delta handling: normal (1), duplicate (0), discontinuity (other); first frame sets baseline.
- Boundary mismatch: FHP disagrees with bytes still needed => recover and resume at FHP.
- Oversized packet: emit event, count past bytes without storing.
- Flush treats unfinished packet as interrupted.
- Emit documented events for every fault.

## Acceptance criteria
- [ ] `tests/faults/test_faults.c` covers checksum failure, invalid/unsupported frame, discontinuity, duplicate, boundary mismatch, oversize, and flush.
- [ ] Disabled test property removed for `test_faults`.
- [ ] No channel state change on checksum failure.
- [ ] No incomplete packet reported as complete.
- [ ] Every fault produces the documented event and action.
- [ ] No sanitizer errors.

## Notes
- Known limit: losing exactly 256 frames can look continuous; boundary check catches some cases, not all.
