/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define dwc_login_DWCi_HandleGPError ov030_02218620_usa_context
#define DWCi_UpdateServersAsync ov030_02219488_usa_context
#define gFriendState target_02252a08
#define DWCi_StopLogin target_0221854c
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_StopLogin();
extern FriendState gFriendState;

/* Ends the login if GameSpy's result is an error (codes -61001 and on). */
u32 dwc_login_DWCi_HandleGPError(u32 result, s32 unused, s32 code) {
    s32 detail;
    u32 gpResult;
    u32 error;

    error = result;
    detail = code;             /* never used: the results end at 4 */
    gpResult = error;
    if (gpResult == GP_NO_ERROR) {
        return 0U;
    }
    switch (gpResult) {
    default:
        break;
    case GP_MEMORY_ERROR:
        error = DWC_ERROR_FATAL;
        detail = -1;
        break;
    case GP_PARAMETER_ERROR:
        error = DWC_ERROR_FATAL;
        detail = -2;
        break;
    case GP_NETWORK_ERROR:
        error = DWC_ERROR_NETWORK;
        detail = -0xA;
        break;
    case GP_SERVER_ERROR:
        error = DWC_ERROR_NETWORK;
        detail = -0x14;
        break;
    }
    DWCi_StopLogin(error, detail + 0xFFFF11B8);       /* -61000 */
    return gpResult;
}

/* Begins to bring the friend list up to date with the server. Without a
 * list one of the two parts counts as done; the first one is counted here. */
void DWCi_UpdateServersAsync(s32 unused1, s32 unused2, UpdateServersCallback updateCallback, void *updateParam,
                             FriendStatusCallback statusCallback, void *statusParam,
                             DeleteFriendCallback deleteCallback, void *deleteParam) {
    gFriendState.control->updateCallback = updateCallback;
    gFriendState.control->updateParam = updateParam;
    gFriendState.control->statusCallback = statusCallback;
    gFriendState.control->statusParam = statusParam;
    gFriendState.control->deleteCallback = deleteCallback;
    gFriendState.control->deleteParam = deleteParam;
    gFriendState.control->changed = 0;
    gFriendState.control->updateState = 0;
    gFriendState.control->updatesDone = 0U;
    gFriendState.control->updateIndex = 0;
    gFriendState.control->state = 1;
    if (gFriendState.control->friends == 0) {
        gFriendState.control->updatesDone = (u8) (gFriendState.control->updatesDone + 1);
    }
    gFriendState.control->updatesDone = (u8) (gFriendState.control->updatesDone + 1);
}
