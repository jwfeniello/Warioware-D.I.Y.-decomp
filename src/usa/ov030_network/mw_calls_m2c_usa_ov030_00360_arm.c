/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_DoNatNegotiationAsync ov030_0221d13c_usa_m2c
#define DWCi_GetDefaultMatchFilter ov030_0221cde8_usa_m2c
#define DWCi_FinishCancelMatching ov030_0221fb54_usa_m2c
#define DWCi_ClearGameMatchKeys ov030_022208bc_usa_m2c
#define DWCi_GetMatchCnt target_02221b20
#define gGameMatchKeys target_02252a5c
#define str_dwc_pid target_02250898
#define ServerBrowserSendNatNegotiateCookieToServerA target_0207424c
#define OS_SNPrintf target_02092cfc
#define MIi_CpuClear32 target_02095524
#define DWC_Free target_02215c0c
#define DWCi_SetGPStatus target_022197a0
#define DWCi_CloseMatching target_0221cb50
#define dwc_match_DWCi_HandleGPError target_02220f80
#define DWCi_HandleSBError target_02220ff4
#define DWCi_NNCompletedCallback target_022216bc
#define DWCi_NNProgressCallback target_022216b8
#define gEmptyStatus target_0225084c
#define str_dwc_mtype target_022508a0
#define str_dwc_mresv target_022508ac
#define str_dwc_mver target_022508b8
#define DWCi_GetDefaultMatchFilter_data_022508d8 target_022508d8
#define gt2AddressToString target_0206f188
#define NNBeginNegotiationWithSocket target_02070474
#define DWCi_GetFriendListIndex target_02219704
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct GameMatchKey {  /* a search key that the game added */
    u32 unused_00;
    void *name;                /* DWC_Alloc */
    u32 unused_08;
} GameMatchKey;

void ServerBrowserSendNatNegotiateCookieToServerA();
void OS_SNPrintf();
void MIi_CpuClear32();
void DWC_Free();
void DWCi_SetGPStatus();
void DWCi_CloseMatching();
s32 dwc_match_DWCi_HandleGPError();
s32 DWCi_HandleSBError();
void DWCi_NNCompletedCallback();
void DWCi_NNProgressCallback();
MatchControl *DWCi_GetMatchCnt();
extern u8 gEmptyStatus[];      /* "" */
extern u8 str_dwc_pid[];
extern u8 str_dwc_mtype[];
extern u8 str_dwc_mresv[];
extern u8 str_dwc_mver[];
extern u8 DWCi_GetDefaultMatchFilter_data_022508d8[];
extern GameMatchKey gGameMatchKeys[154];
s32 target_0206c9dc();         /* gt2GetSocketSOCKET */
s32 gt2AddressToString();
s32 NNBeginNegotiationWithSocket();
s32 DWCi_GetFriendListIndex();

/* Begins to open a way through the routers to another DS: the side that
 * asks sends the cookie by way of the server browser first. Returns
 * GameSpy's error, 0 if it was begun. */
s32 DWCi_DoNatNegotiationAsync(NatNegInfo *info) {
    MatchControl *match;
    s32 error;
    s32 tries;

    if (info->clientIndex == 0) {
        match = DWCi_GetMatchCnt();
        ServerBrowserSendNatNegotiateCookieToServerA(match->serverBrowser, gt2AddressToString(info->ip, 0, 0), info->port, info->cookie);
        if (DWCi_HandleSBError() != 0) {
            return 2;
        }
    }
    tries = 0;
retry:
    error = NNBeginNegotiationWithSocket(target_0206c9dc(*DWCi_GetMatchCnt()->gt2Socket), info->cookie, info->clientIndex, DWCi_NNProgressCallback, DWCi_NNCompletedCallback, info);
    if (error == 0) {
        return error;
    }
    if (error != 3) {
        return error;
    }
    tries += 1;
    if (tries >= 5) {
        return error;
    }
    goto retry;
}

/* The search for other DSes that want the same match: same version, kind
 * and size, with room, not reserved, and not this one. */
void DWCi_GetDefaultMatchFilter(char *filter, s32 ownProfileId, s32 playerCount, s32 matchType) {
    OS_SNPrintf(filter, 0x100, DWCi_GetDefaultMatchFilter_data_022508d8, str_dwc_mver, 3, str_dwc_pid, ownProfileId, playerCount, playerCount, str_dwc_mtype, matchType, str_dwc_mresv, str_dwc_pid);
}

/* Ends a match that was cancelled: the friends see this DS online again,
 * and the game's callback is called with "cancelled". */
void DWCi_FinishCancelMatching(void) {
    MatchControl *match;
    s32 isServer;
    s32 self;
    s32 index;

    DWCi_SetGPStatus(1, gEmptyStatus, 0);
    if (dwc_match_DWCi_HandleGPError() != 0) {
        return;
    }
    DWCi_CloseMatching();
    if (DWCi_GetMatchCnt()->eventProfileId != 0) {
        isServer = 1;
    } else if (DWCi_GetMatchCnt()->matchType == MATCH_TYPE_SC_SERVER) {
        isServer = 1;
    } else {
        isServer = 0;
    }
    if (DWCi_GetMatchCnt()->eventProfileId == 0) {
        self = 1;
    } else {
        self = 0;
    }
    match = DWCi_GetMatchCnt();
    index = DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->eventProfileId);
    match->matchedCallback(0, 1, self, isServer, index, DWCi_GetMatchCnt()->matchedParam);
    DWCi_GetMatchCnt()->cancelState = 0;
}

/* Frees the search keys that the game added. */
void DWCi_ClearGameMatchKeys(void) {
    void *name;
    s32 i;
    GameMatchKey *key;

    i = 0;
    key = gGameMatchKeys;
    do {
        name = key->name;
        if (name != 0) {
            DWC_Free(4, name, 0);
        }
        i += 1;
        key += 1;
    } while (i < 0x9A);
    MIi_CpuClear32(0, gGameMatchKeys, sizeof(gGameMatchKeys));
}
