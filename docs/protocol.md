# Protocol reference

This document records the protocol details used by `ccsds-rx` and notes verification status against CCSDS standards.

## Standards

- **CCSDS 132.0-B-3**, TM Space Data Link Protocol, Blue Book, October 2021 (current issue at time of setup).
- **CCSDS 133.0-B-2**, Space Packet Protocol, Blue Book.

The project brief referenced "CCSDS 132.0 and 133.0 standards" generically. The implementation should be checked against the specific issue in effect for the target mission. Differences between issues should be recorded here.

## Verification status

Checked during repository setup (2026-12-16) against public CCSDS references and standard descriptions:

| Item | Brief value | Verification | Notes |
|---|---|---|---|
| TM primary header size | 6 bytes | Confirmed (132.0-B-3) | |
| TM version | 2 bits, must be 0 | Confirmed | |
| Spacecraft ID | 10 bits | Confirmed | |
| VCID | 3 bits | Confirmed | |
| OCF flag | 1 bit | Confirmed | OCF is 4 bytes at end of frame when present |
| MC frame count | 8 bits | Confirmed | |
| VC frame count | 8 bits, modulo 256 | Confirmed | Used for gap detection |
| Secondary header flag | 1 bit | Confirmed | |
| Sync flag | 1 bit, must be 0 for packets | Confirmed | Sync flag 1 => unsupported in this scope |
| Packet order flag | 1 bit | Confirmed | 0 when sync flag is 0 |
| Segment length ID | 2 bits, `11` when sync flag is 0 | Confirmed | |
| First Header Pointer | 11 bits | Confirmed | Offset of first packet header in data field |
| FHP `0x7FF` | no packet starts in frame | Confirmed (132.0-B-3) | |
| FHP `0x7FE` | only idle data (OID) | Confirmed (132.0-B-3) | |
| Secondary header first byte | 2-bit version + 6-bit length | Confirmed in brief; confirm exact field name/meaning against 132.0-B-3 for mission profile | Total secondary header size = length + 1 byte |
| FECF | 16-bit CRC, last 2 bytes | Confirmed | Present when configured |
| CRC-16 params | poly 0x1021, init 0xFFFF, no reflect, no final XOR | Confirmed (CCSDS CRC-16) | Check value for ASCII `123456789` is `0x29B1` |
| Space Packet primary header size | 6 bytes | Confirmed (133.0-B-2) | |
| Packet version | 3 bits, must be 0 | Confirmed | |
| Packet type | 1 bit | Confirmed | |
| Secondary header flag | 1 bit | Confirmed | |
| APID | 11 bits; `0x7FF` idle | Confirmed | Idle packet: consume, do not deliver |
| Sequence flags | 2 bits | Confirmed | |
| Sequence count | 14 bits | Confirmed | |
| Data length | 16 bits, data field bytes minus 1 | Confirmed (133.0-B-2) | |
| Total packet size | data length + 7 | Confirmed | Range 7..65,542 bytes |

**Not fully verified from authoritative PDF text in this environment:** the exact bit-position wording/diagrams from the standard PDFs. The developer should confirm against the official CCSDS 132.0-B-3 and 133.0-B-2 Blue Books (https://ccsds.org) before claiming compliance.

## Byte/bit order

- All fields are big-endian (network byte order).
- CCSDS numbers bit 0 as the most significant bit of the first transmitted octet.
- Implementation rule: parse with shifts and masks only. Do not use C bit-fields and do not cast byte buffers to structs.

## TM Transfer Frame layout (scope)

For this project (fixed-length, one spacecraft):

```
+---------------------------+----------------------+-------------------+--------+--------+
| Primary Header (6 bytes)  | Secondary Header (*) | Data Field        | OCF(*) | FECF(*) |
+---------------------------+----------------------+-------------------+--------+--------+
```

`(*)` present only when configured/flagged.

### Primary header (6 bytes)

| Field | Bits | Notes |
|---|---:|---|
| Transfer Frame Version Number | 2 | Must be `00` |
| Spacecraft Identifier | 10 | Must match configuration |
| Virtual Channel Identifier | 3 | Selects channel (0-7) |
| Operational Control Field Flag | 1 | If set, 4 trailing bytes before FECF are OCF |
| Master Channel Frame Count | 8 | Exposed |
| Virtual Channel Frame Count | 8 | Gap detection, modulo 256 |
| Transfer Frame Secondary Header Flag | 1 | If set, secondary header follows primary header |
| Synchronisation Flag | 1 | Must be `0` in this scope |
| Packet Order Flag | 1 | `0` when sync flag is `0` |
| Segment Length Identifier | 2 | `11` when sync flag is `0` |
| First Header Pointer | 11 | `0x000`-`0x7FD` offset, `0x7FE` idle, `0x7FF` no start |

### Secondary header

If present, the first byte contains:
- bits 0-1: Transfer Frame Secondary Header Version Number (2 bits)
- bits 2-7: Transfer Frame Secondary Header Length (6 bits)

Total secondary header length is the length field value plus 1 byte (per brief; confirm against mission profile).

### Frame Error Control Field (FECF)

- 16-bit CRC, last 2 bytes of the frame when present.
- CRC-16/CCITT-FALSE parameters:
  - polynomial: `0x1021`
  - initial value: `0xFFFF`
  - no reflection (input/output)
  - no final XOR
- Computed over all frame bytes preceding the FECF.
- Check value for ASCII `123456789`: `0x29B1`.

## Space Packet layout

```
+---------------------------+-----------------------------+
| Primary Header (6 bytes)  | Packet Data Field (variable)|
+---------------------------+-----------------------------+
```

### Primary header (6 bytes)

| Field | Bits | Notes |
|---|---:|---|
| Version Number | 3 | Must be `000` |
| Packet Type | 1 | Exposed |
| Secondary Header Flag | 1 | Exposed, not interpreted by this library |
| Application Process Identifier (APID) | 11 | `0x7FF` = idle packet (consume, do not deliver) |
| Sequence Flags | 2 | Exposed |
| Packet Sequence Count / Name | 14 | Exposed |
| Packet Data Length | 16 | Number of bytes in Packet Data Field minus 1 |

Total packet size = `Packet Data Length + 7` bytes. Range 7..65,542 bytes.

## Test vectors (from brief)

### TM primary header

Bytes: `04 22 00 05 18 00`

Decoded:
- Version: 0
- Spacecraft ID: `0x042`
- VCID: 1
- OCF flag: 0
- MC frame count: 0
- VC frame count: 5
- Secondary header flag: 0
- Sync flag: 0
- Packet order flag: 0
- Segment length ID: `11b` (3)
- First Header Pointer: 0

### Space Packet primary header

Bytes: `00 64 C0 01 00 03 DE AD BE EF`

Decoded:
- Version: 0
- Type: 0
- Secondary header flag: 0
- APID: `0x064`
- Sequence flags: `11b` (3)
- Sequence count: 1
- Data length: 3 (=> 4 data bytes)
- Total packet size: 10 bytes

## Known protocol-handling limits

- Losing exactly 256 frames on a virtual channel leaves the 8-bit VC counter looking continuous. The boundary/FHP check may catch some cases but not all. Documented; per-APID sequence count checking is an optional extension.
- No frame reordering is supported.
- FECF detects corruption; it does not correct it.
