# Milestone 5: Salvage mode

## Goal
Implement salvage recovery policy alongside strict mode.

## Scope
- Strict: discard unfinished packet on fault (default).
- Salvage: deliver continuous leading bytes, marked incomplete (`complete == 0`).
- Neither mode fills gaps, joins data across a fault, or presents a fragment as complete.

## Acceptance criteria
- [ ] `tests/faults/test_salvage.c` covers strict discard and salvage delivery.
- [ ] Disabled test property removed for `test_salvage`.
- [ ] Salvaged fragments are clearly marked incomplete and include available/expected lengths as defined.
- [ ] No incomplete packet reported as complete.
- [ ] No sanitizer errors.
