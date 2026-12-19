/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_EndUpdateServers ov030_02219c7c_usa_m2c
#define DWCi_GPSendBuddyRequest ov030_02219f1c_usa_m2c
#define DWCi_GetPersCallbackLevel ov030_0221a7a8_usa_m2c
#define DWCi_NNFreeNegotiateList ov030_0221a9cc_usa_m2c
#define DWCi_ShutdownMatch ov030_0221c724_usa_m2c
#define gMatchState target_02252a1c
#define gFriendState target_02252a08
#define DWC_Free target_02215c0c
#define NNFreeNegotiateList target_0206fb74
#define DWCi_HandleFriendGPError target_0221a00c
#define DWCi_ClearGameMatchKeys target_022208bc
#define DWCi_SetMatchCnt target_02221b10
#define gEmptyReason target_0225083c
#define gpSendBuddyRequestA target_0205d86c
/* NAMES END */
#include "wwdiy/dwc_core.h"

void NNFreeNegotiateList();
void DWC_Free();
void DWCi_HandleFriendGPError();
void DWCi_ClearGameMatchKeys();
void DWCi_SetMatchCnt();
extern u8 gEmptyReason[];      /* "" */
extern FriendState gFriendState;
extern MatchState gMatchState;
s32 gpSendBuddyRequestA();

/* The friend list is up to date. */
void DWCi_EndUpdateServers(void) {
    gFriendState.control->updateCallback(0, gFriendState.control->changed, gFriendState.control->updateParam);
    gFriendState.control->state = 2;
}

s32 DWCi_GPSendBuddyRequest(s32 profileId) {
    s32 result;

    result = gpSendBuddyRequestA(gFriendState.control->gpConnection, profileId, gEmptyReason);
    DWCi_HandleFriendGPError();
    return result;
}

s32 DWCi_GetPersCallbackLevel(void) {
    return gFriendState.control->persCallbackLevel;
}

/* Drops all NAT negotiations; later, if called by one of them. */
void DWCi_NNFreeNegotiateList(void) {
    if (gMatchState.inNegotiator != 0) {
        gMatchState.freeNegotiators = 1;
        return;
    }
    NNFreeNegotiateList();
}

/* Frees what matchmaking allocated. */
void DWCi_ShutdownMatch(void) {
    DWCi_SetMatchCnt(0);
    if (gMatchState.memory_08 != 0) {
        DWC_Free(4, gMatchState.memory_08, 0);
        gMatchState.memory_08 = 0;
    }
    DWCi_ClearGameMatchKeys();
    if (gMatchState.minComplete != 0) {
        DWC_Free(4, gMatchState.minComplete, 0);
        gMatchState.minComplete = 0;
    }
    gMatchState.scConnectBlock = 0;
    gMatchState.scConnectBlocked = 0;
}
