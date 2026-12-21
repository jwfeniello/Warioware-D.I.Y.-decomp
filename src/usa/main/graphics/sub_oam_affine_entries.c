#include "wwdiy/widget.h"

int NNS_G2dEntryOamManagerOam();                     /* NitroSystem: enters OAM entries in a manager */
void NNS_G2dEntryOamManagerAffine();
extern OamManager gSubOamManager;          /* gOamSystem.managers[SCREEN_SUB] */

/* Three of the functions the extended OAM managers call back
 * (OamCallbacks, set by InitOamSystem): they pass on to the OAM manager of
 * their screen. The result of the call is the result of the function. */

/* Enters an OAM entry for the sub screen. */
void AddSubOamEntry(int entry) {
    NNS_G2dEntryOamManagerOam(&gSubOamManager, entry, 1);
}

/* Enters a set of affine parameters for the sub and the main screen. */
void AddSubAffineEntry(int affine) {
    NNS_G2dEntryOamManagerAffine(&gSubOamManager, affine);
}

void AddMainAffineEntry(int affine) {
    NNS_G2dEntryOamManagerAffine(&gOamSystem, affine);
}
