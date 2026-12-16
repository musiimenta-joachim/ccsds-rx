#include "../test.h"
#include "ccsds_rx.h"

/*
 * Milestone 3: Fault handling.
 *
 * Cases to cover (from brief):
 * - checksum failure: event emitted, no channel state change
 * - invalid/unsupported frame: rejected
 * - frame discontinuity (delta != 0,1): recovery policy applied
 * - duplicate frame (delta == 0): ignored, event emitted
 * - boundary mismatch (FHP disagrees with bytes still needed): recover, resume at FHP
 * - oversized packet: event + count past bytes without storing
 * - flush treats unfinished packet as interrupted
 */
int main(void) {
    fprintf(stderr, "TODO(M3): implement fault-handling tests\n");
    return 1;
}
