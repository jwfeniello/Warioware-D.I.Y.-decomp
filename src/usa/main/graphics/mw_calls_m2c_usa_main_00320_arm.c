/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSubAffineCapacity main_0200b474_usa_m2c
#define GetMainAffineCapacity main_0200b460_usa_m2c
#define AddMainOamEntry main_0200b488_usa_m2c
#define GetMainOamCapacity main_0200b438_usa_m2c
#define GetSubOamCapacity main_0200b44c_usa_m2c
#define gOamSystem target_021a0b70
#define GetRangeCountAt4 target_0208911c
#define GetRangeCountAtA target_02089160
#define gSubOamManager target_021a0b8c
/* NAMES END */
#include "wwdiy/widget.h"

int target_02088c5c();                     /* NitroSystem: enters OAM entries in a manager */
int GetRangeCountAt4();                    /* the OAM entries a manager has left */
int GetRangeCountAtA();                    /* the affine parameters it has left */
extern OamManager gSubOamManager;          /* gOamSystem.managers[SCREEN_SUB] */

/* Functions the extended OAM managers call back (OamCallbacks, set by
 * InitOamSystem): they pass on to the OAM manager of their screen. The result
 * of the call is the result of the function. */
void GetSubAffineCapacity(void) {
    GetRangeCountAtA(&gSubOamManager);
}

void GetMainAffineCapacity(void) {
    GetRangeCountAtA(&gOamSystem);
}

void AddMainOamEntry(int entry) {
    target_02088c5c(&gOamSystem, entry, 1);
}

void GetMainOamCapacity(void) {
    GetRangeCountAt4(&gOamSystem);
}

void GetSubOamCapacity(void) {
    GetRangeCountAt4(&gSubOamManager);
}
