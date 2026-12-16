#include "../test.h"
#include "ccsds_rx.h"

/*
 * Milestone 4: Multiple virtual channels.
 *
 * Cases to cover (from brief):
 * - up to 8 virtual channels
 * - damage on one channel leaves other channels' output byte-for-byte identical to a clean run
 * - independent per-channel state and events
 */
int main(void) {
    fprintf(stderr, "TODO(M4): implement multi-channel independence tests\n");
    return 1;
}
