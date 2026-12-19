/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddSubOamEntry main_0200b4a4_usa_m2c
#define AddSubAffineEntry main_0200b4d8_usa_m2c
#define AddMainAffineEntry main_0200b4c0_usa_m2c
#define NNS_G2dEntryOamManagerAffine target_02088d2c
#define gSubOamManager target_021a0b8c
#define NNS_G2dEntryOamManagerOam target_02088c5c
#define gOamSystem target_021a0b70
/* NAMES END */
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
