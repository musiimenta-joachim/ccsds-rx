#include <stddef.h>
#include <stdint.h>
#include "ccsds_rx.h"

/*
 * libFuzzer harness (Milestone 6).
 *
 * TODO(M6): initialise a receiver with a fixed config and a caller-supplied buffer,
 * then feed the fuzzer input as one or more frames. The harness must not crash,
 * leak, or invoke undefined behaviour.
 */

static void on_packet(void *user, const ccsds_rx_packet_view_t *packet) {
    (void)user;
    (void)packet;
}

static void on_event(void *user, const ccsds_rx_event_t *event) {
    (void)user;
    (void)event;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    /* TODO(M6): wire this up once init/push_frame are implemented. */
    (void)data;
    (void)size;
    (void)on_packet;
    (void)on_event;
    return 0;
}
