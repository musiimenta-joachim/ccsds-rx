#include "../test.h"
#include "parse.h"

#include <stdint.h>
#include <stddef.h>

/*
 * Milestone 1: TM primary header parser.
 *
 * Vector from brief:
 *   04 22 00 05 18 00
 *   => spacecraft ID 0x42, virtual channel 1, virtual channel count 5, FHP 0.
 *
 * When you implement parsing, make this test pass. Keep wire parsing shift/mask
 * based (no bit-fields, no struct casts).
 */
int main(void) {
    const uint8_t frame[] = { 0x04, 0x22, 0x00, 0x05, 0x18, 0x00 };
    ccsds_rx_tm_primary_header_t hdr;
    ccsds_rx_status_t st;

    /* Zero header for determinism. */
    {
        unsigned char *p = (unsigned char *)&hdr;
        size_t i;
        for (i = 0; i < sizeof(hdr); i++) p[i] = 0;
    }

    st = ccsds_rx_tm_parse_primary(frame, sizeof(frame), &hdr);
    TEST_ASSERT_EQ_U32(st, (unsigned)CCSDS_RX_OK);

    TEST_ASSERT_EQ_U32(hdr.version, 0u);
    TEST_ASSERT_EQ_U32(hdr.spacecraft_id, 0x042u);
    TEST_ASSERT_EQ_U32(hdr.vcid, 1u);
    TEST_ASSERT_EQ_U32(hdr.ocf_flag, 0u);
    TEST_ASSERT_EQ_U32(hdr.mc_count, 0u);
    TEST_ASSERT_EQ_U32(hdr.vc_count, 5u);
    TEST_ASSERT_EQ_U32(hdr.sh_flag, 0u);
    TEST_ASSERT_EQ_U32(hdr.sync_flag, 0u);
    TEST_ASSERT_EQ_U32(hdr.packet_order_flag, 0u);
    TEST_ASSERT_EQ_U32(hdr.segment_length_id, 3u); /* binary 11 */
    TEST_ASSERT_EQ_U32(hdr.first_header_pointer, 0u);

    printf("test_tm_header: OK\n");
    return 0;
}
