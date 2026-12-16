#include "../test.h"
#include "ccsds_rx.h"

/*
 * Milestone 5: Salvage mode.
 *
 * Cases to cover (from brief):
 * - strict discards unfinished packet on fault
 * - salvage delivers continuous leading bytes, marked incomplete
 * - neither fills gaps, joins data across a fault, or presents fragment as complete
 * - flush in salvage mode delivers/marks per policy
 */
int main(void) {
    fprintf(stderr, "TODO(M5): implement salvage-mode tests\n");
    return 1;
}
