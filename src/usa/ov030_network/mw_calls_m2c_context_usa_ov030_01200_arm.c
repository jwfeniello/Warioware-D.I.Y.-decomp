/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesettest_acAlloc ov030_0223a790_usa_context
#define scenesettest_acFree ov030_0223a7a4_usa_context
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_HEAPlFree2 target_0224391c
/* NAMES END */
#include "wwdiy/dwc_util.h"

/* ---- "Testing connection..." (scenesettest.c) ---- */

/* The memory of the connection library. */
void *scenesettest_acAlloc(int name, int size) {
    return DWCi_HEAPlAllocEx(size, 32);
}

void scenesettest_acFree(int name, void *block) {
    DWCi_HEAPlFree2(block);
}
