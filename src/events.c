#include "internal.h"

/*
 * Event construction and callback dispatch.
 *
 * TODO(M3): populate event fields (channel known, expected/received counts,
 *           affected bytes, action taken) and invoke cfg.on_event when non-NULL.
 * TODO: define stable action codes in docs/architecture.md.
 */

void ccsds_rx_emit_event(struct ccsds_rx *rx, const ccsds_rx_event_t *event) {
    (void)rx;
    (void)event;
    /* Stub: no-op until implemented. */
}
