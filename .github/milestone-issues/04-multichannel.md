# Milestone 4: Multiple virtual channels

## Goal
Support up to 8 virtual channels with independent state and events.

## Scope
- Per-channel state, counters, buffers, and recovery.
- Channel enable/disable via config.
- Events carry channel when trusted.

## Acceptance criteria
- [ ] `tests/unit/test_multichannel.c` demonstrates independent channels.
- [ ] Damage on one channel leaves other channels' output byte-for-byte identical to a clean run.
- [ ] Disabled test property removed for `test_multichannel`.
- [ ] No cross-channel state leakage.
- [ ] No sanitizer errors.
