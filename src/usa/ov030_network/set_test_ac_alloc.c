#include "wwdiy/dwc_util.h"

/* ---- "Testing connection..." (scenesettest.c) ---- */

/* The memory of the connection library. */
void *scenesettest_acAlloc(int name, int size) {
    return DWCi_HEAPlAllocEx(size, 32);
}

void scenesettest_acFree(int name, void *block) {
    DWCi_HEAPlFree2(block);
}
