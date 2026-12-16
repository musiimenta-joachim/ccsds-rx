#include "parse.h"

/*
 * CRC-16/CCITT-FALSE for TM Frame Error Control Field.
 * Polynomial 0x1021, initial value 0xFFFF, no reflection, no final XOR.
 * Check value for ASCII "123456789" is 0x29B1.
 *
 * TODO(M1): implement ccsds_rx_crc16().
 */

uint16_t ccsds_rx_crc16(const uint8_t *data, size_t len) {
    (void)data;
    (void)len;
    /* Stub: returns 0 so callers cannot mistake this for a real result. */
    return 0u;
}
