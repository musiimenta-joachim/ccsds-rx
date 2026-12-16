/**
 * @file internal.h
 * @brief Internal definitions for ccsds-rx (not part of the public API).
 *
 * This file is a starting point. The developer will extend it as modules are implemented.
 */
#ifndef CCSDS_RX_INTERNAL_H
#define CCSDS_RX_INTERNAL_H

#include "ccsds_rx.h"

#include <stddef.h>
#include <stdint.h>

/* Channel states as described in the project brief. */
typedef enum ccsds_rx_channel_state {
    CCSDS_RX_CH_SEARCHING = 0,
    CCSDS_RX_CH_READY,
    CCSDS_RX_CH_COLLECTING_HEADER,
    CCSDS_RX_CH_COLLECTING_BODY,
    CCSDS_RX_CH_SKIPPING
} ccsds_rx_channel_state_t;

/*
 * Opaque instance definition.
 * The developer will flesh this out during milestones (buffer layout, per-channel
 * state, configuration copy, etc.). Keep the struct definition in src/ only.
 */
struct ccsds_rx {
    ccsds_rx_config_t cfg;
    uint8_t initialized; /* non-zero when init completed successfully */
};

#endif /* CCSDS_RX_INTERNAL_H */
