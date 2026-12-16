/**
 * @file ccsds_rx.h
 * @brief Public API for ccsds-rx: a CCSDS TM/Space Packet receive/reassembly library.
 *
 * The library accepts whole, already-synchronised, fixed-length TM Transfer Frames
 * for one spacecraft ID, reassembles Space Packets per virtual channel, and reports
 * faults through events. It performs no dynamic allocation.
 *
 * Threading: one thread per instance. No mutable global state.
 * Callbacks: pointers passed to callbacks are valid only for the duration of the
 * callback. Calling back into the same ccsds_rx_t instance from a callback is not
 * allowed.
 */
#ifndef CCSDS_RX_H
#define CCSDS_RX_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- Status codes --------------------------------------------------------- */

typedef enum ccsds_rx_status {
    CCSDS_RX_OK = 0,
    CCSDS_RX_ERR_NULL = 1,
    CCSDS_RX_ERR_INVALID_CONFIG = 2,
    CCSDS_RX_ERR_BUFFER_TOO_SMALL = 3,
    CCSDS_RX_ERR_NOT_IMPLEMENTED = 4,
    CCSDS_RX_ERR_BAD_ALIGNMENT = 5
} ccsds_rx_status_t;

/* --- Recovery mode -------------------------------------------------------- */

typedef enum ccsds_rx_recovery_mode {
    CCSDS_RX_RECOVERY_STRICT = 0,  /* discard unfinished packets on fault */
    CCSDS_RX_RECOVERY_SALVAGE = 1  /* deliver continuous leading bytes, marked incomplete */
} ccsds_rx_recovery_mode_t;

/* --- Events --------------------------------------------------------------- */

typedef enum ccsds_rx_event_type {
    CCSDS_RX_EVENT_CHECKSUM_FAILURE = 0,
    CCSDS_RX_EVENT_INVALID_FRAME,
    CCSDS_RX_EVENT_UNSUPPORTED_FRAME,
    CCSDS_RX_EVENT_FRAME_DISCONTINUITY,
    CCSDS_RX_EVENT_DUPLICATE_FRAME,
    CCSDS_RX_EVENT_BOUNDARY_MISMATCH,
    CCSDS_RX_EVENT_INVALID_PACKET_HEADER,
    CCSDS_RX_EVENT_PACKET_DISCARDED,
    CCSDS_RX_EVENT_FRAGMENT_SALVAGED,
    CCSDS_RX_EVENT_PACKET_TOO_LARGE,
    CCSDS_RX_EVENT_SYNC_REGAINED
} ccsds_rx_event_type_t;

typedef struct ccsds_rx_event {
    ccsds_rx_event_type_t type;
    uint8_t channel;           /* virtual channel; meaningful only when channel_known is non-zero */
    uint8_t channel_known;     /* non-zero when channel is trusted */
    uint8_t expected_count;    /* expected VC frame count (mod 256), when applicable */
    uint8_t received_count;    /* received VC frame count, when applicable */
    uint32_t affected_bytes;   /* bytes affected/discarded/salvaged, when applicable */
    uint32_t action;           /* implementation-defined action code; see docs/architecture.md */
} ccsds_rx_event_t;

/* --- Packet view ---------------------------------------------------------- */

/**
 * A view of a reassembled Space Packet delivered to the application.
 *
 * @note The data pointer is valid only during the packet callback.
 * @note complete is non-zero only when the full packet was received without a fault.
 * @note expected_length is 0 when the expected length is unknown.
 */
typedef struct ccsds_rx_packet_view {
    uint8_t channel;           /* virtual channel ID (0-7) */
    uint8_t version;           /* packet version (must be 0 for supported packets) */
    uint8_t type;              /* packet type bit */
    uint8_t secondary_header;  /* secondary header flag */
    uint16_t apid;             /* application process ID (11 bits) */
    uint8_t sequence_flags;    /* 2-bit sequence flags */
    uint16_t sequence_count;   /* 14-bit sequence count */
    uint16_t data_length;      /* packet data length field */
    const uint8_t *data;       /* pointer to packet bytes (primary header + data field) */
    size_t length;             /* number of bytes available at data */
    size_t expected_length;    /* total expected packet size, or 0 if unknown */
    uint8_t complete;          /* non-zero if the packet is complete and trustworthy */
} ccsds_rx_packet_view_t;

/* --- Callbacks ------------------------------------------------------------ */

typedef void (*ccsds_rx_packet_cb)(void *user, const ccsds_rx_packet_view_t *packet);
typedef void (*ccsds_rx_event_cb)(void *user, const ccsds_rx_event_t *event);

/* --- Configuration -------------------------------------------------------- */

typedef struct ccsds_rx_config {
    uint16_t spacecraft_id;        /* 10-bit spacecraft ID */
    uint16_t frame_length;         /* fixed TM frame length in bytes */
    uint8_t has_frame_error_control; /* non-zero if a 2-byte Frame Error Control Field is present */
    uint8_t enabled_channels[8];   /* non-zero to enable a virtual channel (index = VCID) */
    size_t max_packet_size;        /* maximum accepted Space Packet size in bytes (7..65542) */
    ccsds_rx_recovery_mode_t recovery_mode;
    ccsds_rx_packet_cb on_packet;  /* required */
    ccsds_rx_event_cb on_event;    /* optional, may be NULL */
    void *user;                    /* passed through to callbacks */
} ccsds_rx_config_t;

/* --- Opaque handle -------------------------------------------------------- */

typedef struct ccsds_rx ccsds_rx_t;

/* --- API ------------------------------------------------------------------ */

/**
 * Compute the number of bytes required for an instance configured with @p cfg.
 * The returned size is suitable for a caller-allocated buffer passed to ccsds_rx_init.
 *
 * @param cfg  Configuration to evaluate. Must not be NULL.
 * @return Required size in bytes, or 0 if cfg is invalid.
 */
size_t ccsds_rx_required_size(const ccsds_rx_config_t *cfg);

/**
 * Initialise a receiver instance in caller-supplied memory.
 *
 * @param mem       Caller-allocated memory. Must be suitably aligned for pointer access.
 * @param mem_size  Size of @p mem in bytes.
 * @param cfg       Configuration. Copied/validated during init.
 * @param out       Receives the instance handle on success.
 * @return CCSDS_RX_OK on success, or an error code.
 */
ccsds_rx_status_t ccsds_rx_init(void *mem, size_t mem_size,
                                const ccsds_rx_config_t *cfg,
                                ccsds_rx_t **out);

/**
 * Process one whole, synchronised, fixed-length TM Transfer Frame.
 *
 * @param rx     Instance handle.
 * @param frame  Frame bytes.
 * @param len    Frame length in bytes.
 * @return CCSDS_RX_OK if the frame was accepted for processing, or an error code.
 *         Protocol faults are reported via the event callback and may still return OK
 *         when the frame was consumed; see docs/architecture.md.
 */
ccsds_rx_status_t ccsds_rx_push_frame(ccsds_rx_t *rx,
                                      const uint8_t *frame,
                                      size_t len);

/**
 * Flush any in-progress packet assembly. Unfinished packets are treated as interrupted
 * and handled according to the configured recovery mode.
 *
 * @param rx Instance handle.
 * @return CCSDS_RX_OK on success, or an error code.
 */
ccsds_rx_status_t ccsds_rx_flush(ccsds_rx_t *rx);

/**
 * Reset all channel state and discard any partially assembled data.
 * Configuration remains unchanged.
 *
 * @param rx Instance handle.
 */
void ccsds_rx_reset(ccsds_rx_t *rx);

#ifdef __cplusplus
}
#endif

#endif /* CCSDS_RX_H */
