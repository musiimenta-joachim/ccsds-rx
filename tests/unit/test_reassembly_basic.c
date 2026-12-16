#include "../test.h"
#include "ccsds_rx.h"

/*
 * Milestone 2: One-channel strict reassembly.
 *
 * Cases to cover (from brief):
 * - complete packet in one frame
 * - packet header split across frames
 * - multiple packets in one frame
 * - packet spanning many frames
 * - idle packet (APID 0x7FF) consumed, not delivered
 * - FHP 0x7FE (idle data only) leaves partial packet unchanged
 *
 * Suggested approach:
 * - build deterministic frames with the tools/frame_gen helper
 * - use a capturing packet callback to assert bytes and completeness
 */
int main(void) {
    fprintf(stderr, "TODO(M2): implement one-channel strict reassembly tests\n");
    return 1;
}
