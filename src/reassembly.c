#include "internal.h"
#include "parse.h"

/*
 * Space Packet reassembly.
 *
 * TODO(M1): parse Space Packet primary header (6 bytes).
 * TODO(M2): handle FHP, searching/collecting states, split headers, multiple packets/frame.
 * TODO(M3): boundary mismatch detection, oversize handling.
 * TODO(M5): salvage delivery of continuous leading bytes.
 */

ccsds_rx_status_t ccsds_rx_space_packet_parse_primary(const uint8_t *buf, size_t len,
                                                      ccsds_rx_space_packet_primary_header_t *out) {
    (void)buf;
    (void)len;
    (void)out;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}

ccsds_rx_status_t ccsds_rx_reassembly_push(struct ccsds_rx *rx, uint8_t vcid,
                                            const uint8_t *data, size_t len,
                                            uint16_t first_header_pointer) {
    (void)rx;
    (void)vcid;
    (void)data;
    (void)len;
    (void)first_header_pointer;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}
