#include "../test.h"
#include "parse.h"

#include <stdint.h>
#include <stddef.h>

/*
 * Milestone 1: Space Packet primary header parser.
 *
 * Vector from brief:
 *   00 64 C0 01 00 03 DE AD BE EF
 *   => APID 0x064, sequence count 1, 4 data bytes.
 *
 * Total packet size is data_length + 7.
 */
int main(void) {
    const uint8_t pkt[] = { 0x00, 0x64, 0xC0, 0x01, 0x00, 0x03, 0xDE, 0xAD, 0xBE, 0xEF };
    ccsds_rx_space_packet_primary_header_t hdr;
    ccsds_rx_status_t st;

    {
        unsigned char *p = (unsigned char *)&hdr;
        size_t i;
        for (i = 0; i < sizeof(hdr); i++) p[i] = 0;
    }

    st = ccsds_rx_space_packet_parse_primary(pkt, sizeof(pkt), &hdr);
    TEST_ASSERT_EQ_U32(st, (unsigned)CCSDS_RX_OK);

    TEST_ASSERT_EQ_U32(hdr.version, 0u);
    TEST_ASSERT_EQ_U32(hdr.type, 0u);
    TEST_ASSERT_EQ_U32(hdr.secondary_header_flag, 0u);
    TEST_ASSERT_EQ_U32(hdr.apid, 0x064u);
    TEST_ASSERT_EQ_U32(hdr.sequence_flags, 3u);
    TEST_ASSERT_EQ_U32(hdr.sequence_count, 1u);
    TEST_ASSERT_EQ_U32(hdr.data_length, 3u);
    /* Total size = data_length + 7 = 10 bytes. */
    TEST_ASSERT_EQ_U32((unsigned)(hdr.data_length + 7u), 10u);

    printf("test_space_packet: OK\n");
    return 0;
}
