#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"

extern FriendState gFriendState;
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
