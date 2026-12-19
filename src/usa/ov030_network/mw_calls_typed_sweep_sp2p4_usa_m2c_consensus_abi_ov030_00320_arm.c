/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_DeleteFriendFromList ov030_02219cb4_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gFriendState target_02252a08
#define MI_CpuFill8 target_0209561c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern FriendState gFriendState;
void MI_CpuFill8(u32, s32, u32);

/* Clears a friend that is in the list twice; the game is told which entry
 * went and which one it was the same as. */
void DWCi_DeleteFriendFromList(s32 friends, u8 deletedIndex, s32 index) {
    void (*callback)(s32, s32, void *);

    if (gFriendState.control == NULL) {
        return;
    }
    MI_CpuFill8((deletedIndex * 0xC) + friends, 0, 0xCU);
    callback = gFriendState.control->deleteCallback;
    if (callback == NULL) {
        return;
    }
    callback(deletedIndex, index, gFriendState.control->deleteParam);
}
