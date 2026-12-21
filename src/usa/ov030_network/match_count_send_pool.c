#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_DWCs_HasSendPoolSpace target_02221bc4
#define Call_DWCi_GetMatchCnt target_02221b20

void MI_CpuFill8();
void DWCi_StopMatching();
void DWCi_HandleQR2Error();
void DWCs_InitSendPool();
void DWCs_FlushSendPoolWith();
extern SendPool gSendPool;
extern s32 Call_DWCs_HasSendPoolSpace();
extern MatchState gMatchState;
extern Transport *gTransport;
s32 gt2Send();
s32 DWCi_IsError();
s32 DWC_IsValidAID();
s32 DWCi_IsValidAID();
s32 DWCs_GetRequiredHeaderSize();
s32 DWCs_GetSendState();
s32 DWCs_GetOutgoingBufferFreeSize();
MatchControl *Call_DWCi_GetMatchCnt();

void DWCi_SetMatchCnt(MatchControl *control) {
    gMatchState.control = control;
}

/* Whether a message of a type (1: the game's) can be sent to a player now:
 * he is connected, nothing is being sent and the header fits. */
s32 DWCi_IsSendableReliable(u8 aid, s16 type) {
    s32 freeSize;

    if ((DWCi_IsError() != 0) || ((type == 1) && (DWC_IsValidAID(aid) == 0)) || (DWCi_IsValidAID(aid) == 0)) {
        return 0;
    }
    if (DWCs_GetSendState(aid) == 1) {
        return 0;
    }
    freeSize = DWCs_GetOutgoingBufferFreeSize(aid);
    if (freeSize < DWCs_GetRequiredHeaderSize(type)) {
        return 0;
    }
    if (Call_DWCs_HasSendPoolSpace() != 0) {
        return 1;
    }
    return 0;
}

void DWCs_FlushSendPool(void) {
    DWCs_FlushSendPoolWith(gt2Send);
}

/* Clears the block for the transfers; messages go out in parts of at most
 * 1465 bytes. */
void DWCi_InitTransport(Transport *transport) {
    gTransport = transport;
    MI_CpuFill8(transport, 0, sizeof(Transport));
    gTransport->sendSplitMax = 0x5B9;
    DWCs_InitSendPool();
}

MatchControl *DWCi_GetMatchCnt(void) {
    return gMatchState.control;
}

void DWCi_SetMatchStatus(s32 state) {
    gMatchState.control->state = state;
}

void DWCi_QR2AddErrorCallback(void) {
    DWCi_HandleQR2Error();
}

/* Up to 0x6000 bytes may wait to be sent. */
s32 DWCs_HasSendPoolSpace(void) {
    if (gSendPool.size < 0x6000) {
        return 1;
    }
    return 0;
}

/* Counts a NAT negotiation that failed: after 5, or at once when joining
 * somebody's game, the matchmaking ends with -86420. */
s32 DWCi_ProcessNNFailure(s32 ignoreError) {
    MatchControl *match;

    if (ignoreError != 0) {
        return 1;
    }
    if (Call_DWCi_GetMatchCnt()->matchType != MATCH_TYPE_SC_CLIENT) {
        match = Call_DWCi_GetMatchCnt();
        match->natNegFailureCount = (u8) (match->natNegFailureCount + 1);
    }
    if ((Call_DWCi_GetMatchCnt()->matchType == MATCH_TYPE_SC_CLIENT) || ((u32) Call_DWCi_GetMatchCnt()->natNegFailureCount >= 5U)) {
        DWCi_StopMatching(DWC_ERROR_NETWORK, 0xFFFEAE6C);      /* -86420 */
        return 0;
    }
    return 1;
}
