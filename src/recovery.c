#include "internal.h"

/*
 * Recovery policy application (strict/salvage).
 *
 * TODO(M3): strict discards unfinished packet on fault.
 * TODO(M5): salvage delivers continuous leading bytes marked incomplete.
 * Neither policy fills gaps, joins data across a fault, or presents fragments as complete.
 */

ccsds_rx_status_t ccsds_rx_recovery_handle_fault(struct ccsds_rx *rx, uint8_t vcid,
                                                  ccsds_rx_event_type_t cause) {
    (void)rx;
    (void)vcid;
    (void)cause;
    return CCSDS_RX_ERR_NOT_IMPLEMENTED;
}
