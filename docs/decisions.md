# Decisions

Record significant design decisions here. Keep entries short and factual.

## Template

```
## D-XXX: Title
- Date:
- Status: proposed | accepted | superseded
- Context:
- Decision:
- Consequences:
```

## D-001: C11 library with caller-supplied memory
- Date: 2026-12-16
- Status: accepted
- Context: The library targets embedded/ground systems where dynamic allocation may be disallowed or undesirable.
- Decision: All runtime memory is supplied by the caller via `ccsds_rx_required_size()` + `ccsds_rx_init()`. No `malloc`/`free`.
- Consequences: API requires a two-step init; implementation must compute a deterministic memory layout.

## D-002: Parse wire formats with shifts/masks only
- Date: 2026-12-16
- Status: accepted
- Context: CCSDS fields are big-endian and bit 0 is MSB. C bit-fields are implementation-defined; struct casts have endianness/alignment hazards.
- Decision: All protocol parsing/encoding uses explicit shifts and masks on bytes.
- Consequences: Slightly more verbose code, but portable and auditable.

## D-003: Stubs return NOT_IMPLEMENTED
- Date: 2026-12-16
- Status: accepted
- Context: Repository is a learning scaffold; the developer implements logic milestone by milestone.
- Decision: Unimplemented public/internal functions return `CCSDS_RX_ERR_NOT_IMPLEMENTED` or safe no-op values; tests for future milestones are present but disabled in CTest.
- Consequences: CI stays green from day one; developer enables tests as milestones are completed.

## D-004: No licence selected yet
- Date: 2026-12-16
- Status: proposed
- Context: Repository setup brief requires asking the owner before choosing a licence or making the repository public.
- Decision: Defer licence selection to the owner.
- Consequences: No LICENSE file added; README notes the pending decision.
