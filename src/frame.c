#include "parse.h"

/*
 * TM Transfer Frame primary header parsing and validation.
 *
 * TODO(M1): parse primary header fields with shifts/masks (big-endian).
 * TODO(M1): validate version, spacecraft ID, sync flag, segment length ID.
 * TODO(M1): locate the data field (secondary header length, OCF, FECF).
 *
 * Do not use bit-fields or struct casts for wire formats.
 */

ccsds_rx_status_t ccsds_rx_tm_parse_primary(const uint8_t *frame, size_t len,
                                            ccsds_rx_tm_primary_header_t *out) {
    (void)frame;
    (void)len;
    (void)out;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}

ccsds_rx_status_t ccsds_rx_frame_parse(const uint8_t *frame, size_t len,
                                       const ccsds_rx_config_t *cfg) {
    (void)frame;
    (void)len;
    (void)cfg;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}
