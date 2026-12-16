#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "ccsds_rx.h"

/*
 * Minimal example showing the intended public API usage.
 *
 * This program will compile now, but it will not process real frames until the
 * library is implemented. It exists to keep the API concrete for the developer.
 */

static void on_packet(void *user, const ccsds_rx_packet_view_t *packet) {
    (void)user;
    printf("packet: vc=%u apid=0x%03X seq=%u len=%lu complete=%u\n",
           (unsigned)packet->channel,
           (unsigned)packet->apid,
           (unsigned)packet->sequence_count,
           (unsigned long)packet->length,
           (unsigned)packet->complete);
}

static void on_event(void *user, const ccsds_rx_event_t *event) {
    (void)user;
    printf("event: type=%d channel=%u known=%u expected=%u received=%u affected=%lu\n",
           (int)event->type,
           (unsigned)event->channel,
           (unsigned)event->channel_known,
           (unsigned)event->expected_count,
           (unsigned)event->received_count,
           (unsigned long)event->affected_bytes);
}

int main(void) {
    ccsds_rx_config_t cfg;
    uint8_t *mem = NULL;
    size_t mem_size = 0u;
    ccsds_rx_t *rx = NULL;
    ccsds_rx_status_t st;

    /* Zero config for determinism. */
    {
        unsigned char *p = (unsigned char *)&cfg;
        size_t i;
        for (i = 0; i < sizeof(cfg); i++) p[i] = 0;
    }

    cfg.spacecraft_id = 0x42;
    cfg.frame_length = 1115; /* typical TM frame length; adjust for your mission */
    cfg.has_frame_error_control = 1;
    cfg.enabled_channels[0] = 1;
    cfg.max_packet_size = 65542u;
    cfg.recovery_mode = CCSDS_RX_RECOVERY_STRICT;
    cfg.on_packet = on_packet;
    cfg.on_event = on_event;
    cfg.user = NULL;

    mem_size = ccsds_rx_required_size(&cfg);
    printf("required_size=%lu\n", (unsigned long)mem_size);

    /*
     * TODO(M1+): allocate mem_size bytes with correct alignment, then call
     * ccsds_rx_init(mem, mem_size, &cfg, &rx) and feed frames with
     * ccsds_rx_push_frame().
     */
    st = ccsds_rx_init(mem, mem_size, &cfg, &rx);
    if (st != CCSDS_RX_OK) {
        printf("init returned status=%d (expected until implemented)\n", (int)st);
        return 0;
    }

    /* Example frame push (replace with a real frame). */
    /* st = ccsds_rx_push_frame(rx, frame, sizeof(frame)); */
    /* (void)st; */

    ccsds_rx_flush(rx);
    return 0;
}
