#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"

void NNFreeNegotiateList();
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
