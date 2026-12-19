/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SetMatchCnt ov030_02221b10_usa_m2c
#define DWCi_IsSendableReliable ov030_02221dc0_usa_m2c
#define DWCs_FlushSendPool ov030_02221be0_usa_m2c
#define DWCi_InitTransport ov030_02221ffc_usa_m2c
#define DWCi_GetMatchCnt ov030_02221b20_usa_m2c
#define DWCi_SetMatchStatus ov030_02221b30_usa_m2c
#define DWCi_QR2AddErrorCallback ov030_022214cc_usa_m2c
#define DWCs_HasSendPoolSpace ov030_02221bc4_usa_m2c
#define DWCi_ProcessNNFailure ov030_02221aa0_usa_m2c
#define gMatchState target_02252a1c
#define gTransport target_0225319c
#define MI_CpuFill8 target_0209561c
#define DWCi_StopMatching target_0221bebc
#define DWCi_HandleQR2Error target_02221088
#define DWCs_InitSendPool target_02221b44
#define DWCs_FlushSendPoolWith target_02221bf4
#define gSendPool target_02253194
#define gt2Send target_0206c814
#define DWCi_IsError target_02215b50
#define DWC_IsValidAID target_02217860
#define DWCi_IsValidAID target_02217ae4
#define DWCs_GetRequiredHeaderSize target_02221fdc
#define DWCs_GetSendState target_02222310
#define DWCs_GetOutgoingBufferFreeSize target_0222272c
/* NAMES END */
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
