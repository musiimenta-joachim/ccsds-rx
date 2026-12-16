# Milestone 7: Integration

## Goal
Make the library usable by an external consumer and document its real limits.

## Scope
- Finalize API documentation in `include/ccsds_rx.h` and `docs/`.
- Provide a working example program outside the library internals.
- Cross-check output against an independent CCSDS implementation (record tool/version and results).

## Acceptance criteria
- [ ] Example program builds and demonstrates end-to-end decode/reassembly on a known input.
- [ ] README states supported features and known limits, with no unproven claims of novelty.
- [ ] API docs describe memory model, callback rules, threading, and error/event semantics.
- [ ] Cross-check results recorded in `docs/decisions.md` or a dedicated note.
- [ ] All milestone tests enabled and passing.

## Notes
- If cross-check reveals differences, record them in `docs/protocol.md` and fix or document as a limit.
