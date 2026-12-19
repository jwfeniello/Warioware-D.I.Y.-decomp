/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetOpenCrateSlot ov005_021ed528_usa_GetTransferRecordInPair
/* NAMES END */
#include "wwdiy/center.h"
/* A kind's two slots; the code steps over them as a pair. */
struct Pair {
    CenterCrateSlot record[CENTER_CRATE_SLOTS];
};
extern "C" {
extern int gCenterCrateOwner;
extern CenterWork *gCenterWork;
}

/* The record of a slot of the open crate. */
extern "C" CenterCrateSlot *GetOpenCrateSlot(CenterScene *scene, int kind, int slot) {
    switch (gCenterCrateOwner) {
    case CENTER_CRATE_OWN:
        return &((Pair *)gCenterWork->ownSlots)[kind].record[slot];
    default:
        return &((Pair *)gCenterWork->friendSlots)[kind].record[slot];
    }
}
