/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_StopFriendProcess ov030_02219534_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gFriendState target_02252a08
#define DWCi_SetError target_02215b6c
#define DWC_Free target_02215c0c
#define DWCi_CloseFriendProcess target_0221997c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern FriendState gFriendState;
s32 DWCi_SetError(s32, s32);
s32 DWC_Free(s32, void *, s32);
void DWCi_CloseFriendProcess(void);

/* Ends the friend service with an error; a running update is told of it. */
void DWCi_StopFriendProcess(u32 error, s32 code) {
    s32 state;
    s32 *profileIds;

    if ((gFriendState.control != NULL) && (error != 0)) {
        DWCi_SetError((s32) error, code);
        state = gFriendState.control->state;
        if ((state != 0) && (state != 2)) {
            profileIds = gFriendState.control->profileIds;
            if (profileIds != 0) {
                DWC_Free(4, profileIds, 0);
                gFriendState.control->profileIds = 0;
            }
            gFriendState.control->updateCallback(error, gFriendState.control->changed, gFriendState.control->updateParam);
        }
        DWCi_CloseFriendProcess();
    }
}
