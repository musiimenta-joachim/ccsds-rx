#include "internal.h"

/*
 * Public API stubs.
 *
 * The developer implements these to satisfy the milestones in the brief.
 * Do not add dynamic allocation. Do not add mutable global state.
 */

size_t ccsds_rx_required_size(const ccsds_rx_config_t *cfg) {
    (void)cfg;
    /* TODO(M1+): compute size based on config (instance + per-channel buffers). */
    return 0u;
}

ccsds_rx_status_t ccsds_rx_init(void *mem, size_t mem_size,
                                const ccsds_rx_config_t *cfg,
                                ccsds_rx_t **out) {
    (void)mem;
    (void)mem_size;
    (void)cfg;
    (void)out;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}

ccsds_rx_status_t ccsds_rx_push_frame(ccsds_rx_t *rx,
                                      const uint8_t *frame,
                                      size_t len) {
    (void)rx;
    (void)frame;
    (void)len;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}

ccsds_rx_status_t ccsds_rx_flush(ccsds_rx_t *rx) {
    (void)rx;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}

void ccsds_rx_reset(ccsds_rx_t *rx) {
    (void)rx;
    /* TODO(M2+): reset channel state and discard partial packets. */
}
