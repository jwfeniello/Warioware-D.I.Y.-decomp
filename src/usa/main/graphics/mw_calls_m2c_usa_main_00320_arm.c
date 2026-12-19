/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSubAffineCapacity main_0200b474_usa_m2c
#define GetMainAffineCapacity main_0200b460_usa_m2c
#define AddMainOamEntry main_0200b488_usa_m2c
#define GetMainOamCapacity main_0200b438_usa_m2c
#define GetSubOamCapacity main_0200b44c_usa_m2c
#define gOamSystem target_021a0b70
#define NNS_G2dGetOamManagerOamCapacity target_0208911c
#define NNS_G2dGetOamManagerAffineCapacity target_02089160
#define gSubOamManager target_021a0b8c
#define NNS_G2dEntryOamManagerOam target_02088c5c
/* NAMES END */
#include "wwdiy/widget.h"

int NNS_G2dEntryOamManagerOam();                     /* NitroSystem: enters OAM entries in a manager */
int NNS_G2dGetOamManagerOamCapacity();                    /* the OAM entries a manager has left */
int NNS_G2dGetOamManagerAffineCapacity();                    /* the affine parameters it has left */
extern OamManager gSubOamManager;          /* gOamSystem.managers[SCREEN_SUB] */

/* Functions the extended OAM managers call back (OamCallbacks, set by
 * InitOamSystem): they pass on to the OAM manager of their screen. The result
 * of the call is the result of the function. */

/* How many affine parameter sets each screen's manager has left. */
void GetSubAffineCapacity(void) {
    NNS_G2dGetOamManagerAffineCapacity(&gSubOamManager);
}

void GetMainAffineCapacity(void) {
    NNS_G2dGetOamManagerAffineCapacity(&gOamSystem);
}

/* Enters an OAM entry for the main screen. */
void AddMainOamEntry(int entry) {
    NNS_G2dEntryOamManagerOam(&gOamSystem, entry, 1);
}

/* How many OAM entries each screen's manager has left. */
void GetMainOamCapacity(void) {
    NNS_G2dGetOamManagerOamCapacity(&gOamSystem);
}

void GetSubOamCapacity(void) {
    NNS_G2dGetOamManagerOamCapacity(&gSubOamManager);
}
