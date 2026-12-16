#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/*
 * Frame generator helper (for tests/bench/fuzz).
 *
 * TODO: add helpers to build deterministic TM frames and Space Packets:
 *  - encode primary TM header fields (big-endian, shift/mask)
 *  - optional secondary header
 *  - insert Space Packet(s) and idle fill
 *  - append CRC-16 Frame Error Control Field (poly 0x1021, init 0xFFFF)
 *
 * Keep this tool deterministic: given the same inputs it must emit the same bytes.
 */

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("frame_gen: TODO - implement deterministic TM frame/Space Packet generator\n");
    return 0;
}
