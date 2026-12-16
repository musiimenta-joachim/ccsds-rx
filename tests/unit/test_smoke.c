#include "test.h"
#include "ccsds_rx.h"

static void on_packet(void *user, const ccsds_rx_packet_view_t *packet) {
    (void)user;
    (void)packet;
}

int main(void) {
    /* Smoke test: the library links and the stubs report NOT_IMPLEMENTED. */
    ccsds_rx_config_t cfg;
    ccsds_rx_t *rx = NULL;
    ccsds_rx_status_t st;

    /* Minimal config placeholder. */
    /* (We zero the struct to keep this smoke test deterministic.) */
    {
        unsigned char *p = (unsigned char *)&cfg;
        size_t i;
        for (i = 0; i < sizeof(cfg); i++) {
            p[i] = 0;
        }
    }
    cfg.spacecraft_id = 0x42;
    cfg.frame_length = 32;
    cfg.has_frame_error_control = 0;
    cfg.enabled_channels[0] = 1;
    cfg.max_packet_size = 65542u;
    cfg.recovery_mode = CCSDS_RX_RECOVERY_STRICT;
    cfg.on_packet = on_packet;
    cfg.on_event = NULL;
    cfg.user = NULL;

    /* required_size is not implemented yet; it should return 0 for now. */
    TEST_ASSERT_EQ_U32(ccsds_rx_required_size(&cfg), 0u);

    st = ccsds_rx_init(NULL, 0u, &cfg, &rx);
    TEST_ASSERT_EQ_U32(st, (unsigned)CCSDS_RX_ERR_NOT_IMPLEMENTED);

    st = ccsds_rx_push_frame(NULL, NULL, 0u);
    TEST_ASSERT_EQ_U32(st, (unsigned)CCSDS_RX_ERR_NOT_IMPLEMENTED);

    st = ccsds_rx_flush(NULL);
    TEST_ASSERT_EQ_U32(st, (unsigned)CCSDS_RX_ERR_NOT_IMPLEMENTED);

    ccsds_rx_reset(NULL); /* no-op stub */

    printf("test_smoke: OK\n");
    return 0;
}
