#include "../test.h"

#include <stdint.h>
#include <stddef.h>

/* Implemented in src/crc.c (internal symbol, not part of public API). */
uint16_t ccsds_rx_crc16(const uint8_t *data, size_t len);

int main(void) {
    /* CCSDS Frame Error Control Field example:
     * CRC-16 polynomial 0x1021, init 0xFFFF, no reflection, no final XOR.
     * Check value for ASCII "123456789" is 0x29B1.
     */
    const uint8_t msg[] = {'1','2','3','4','5','6','7','8','9'};
    uint16_t crc = ccsds_rx_crc16(msg, sizeof(msg));
    TEST_ASSERT_EQ_U32(crc, 0x29B1u);

    printf("test_crc_vectors: OK\n");
    return 0;
}
