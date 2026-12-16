#include "internal.h"

/*
 * Per-virtual-channel state and frame counter checks.
 *
 * TODO(M2): track last VC frame count and channel state.
 * TODO(M3): detect discontinuity/duplicate (delta = (current - previous) & 0xFF).
 * TODO(M4): keep channels independent.
 */

ccsds_rx_status_t ccsds_rx_channel_accept_frame(struct ccsds_rx *rx, uint8_t vcid,
                                                uint8_t vc_count) {
    (void)rx;
    (void)vcid;
    (void)vc_count;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}
