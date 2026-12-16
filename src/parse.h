#ifndef CCSDS_RX_PARSE_H
#define CCSDS_RX_PARSE_H

#include "ccsds_rx.h"
#include <stddef.h>
#include <stdint.h>

/*
 * Internal parse result structures.
 * These are not part of the public API; they exist to support testing and
 * internal composition. The developer may evolve them as needed.
 */

typedef struct ccsds_rx_tm_primary_header {
    uint8_t version;
    uint16_t spacecraft_id;
    uint8_t vcid;
    uint8_t ocf_flag;
    uint8_t mc_count;
    uint8_t vc_count;
    uint8_t sh_flag;
    uint8_t sync_flag;
    uint8_t packet_order_flag;
    uint8_t segment_length_id;
    uint16_t first_header_pointer;
} ccsds_rx_tm_primary_header_t;

typedef struct ccsds_rx_space_packet_primary_header {
    uint8_t version;
    uint8_t type;
    uint8_t secondary_header_flag;
    uint16_t apid;
    uint8_t sequence_flags;
    uint16_t sequence_count;
    uint16_t data_length;
} ccsds_rx_space_packet_primary_header_t;

/* TODO(M1): implement. Parse TM primary header (6 bytes) using shifts/masks. */
ccsds_rx_status_t ccsds_rx_tm_parse_primary(const uint8_t *frame, size_t len,
                                            ccsds_rx_tm_primary_header_t *out);

/* TODO(M1): implement. Parse Space Packet primary header (6 bytes) using shifts/masks. */
ccsds_rx_status_t ccsds_rx_space_packet_parse_primary(const uint8_t *buf, size_t len,
                                                      ccsds_rx_space_packet_primary_header_t *out);

/* TODO(M1): implement. CRC-16/CCITT-FALSE over data[0..len). */
uint16_t ccsds_rx_crc16(const uint8_t *data, size_t len);

#endif /* CCSDS_RX_PARSE_H */
