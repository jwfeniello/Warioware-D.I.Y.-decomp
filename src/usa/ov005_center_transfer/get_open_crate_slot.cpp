#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
/* A kind's two slots; the code steps over them as a pair. */
struct Pair {
    CenterCrateSlot record[CENTER_CRATE_SLOTS];
};
extern "C" {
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
