/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ResetMatchParam ov030_0221c7b4_usa_m2c_consensus_sweep_sp2p4_natural
#define DWCi_GetMatchCnt target_02221b20
#define MIi_CpuClear32 target_02095524
#define DWCi_SetMatchStatus target_02221b30
#define MIi_CpuClear16 target_020954c8
#define DWCi_GetMathRand32 target_02216e1c
#define MI_CpuFill8 target_0209561c
#define DWCi_ClearOwnAID target_02217b2c
/* NAMES END */
#include "wwdiy/dwc_core.h"

s32 DWCi_GetMathRand32(s32);
MatchControl *DWCi_GetMatchCnt(void);
void MIi_CpuClear16(s16, u16 *, s32);
void MIi_CpuClear32(s32, void *, s32);
void MI_CpuFill8(u32, s32, u32);
void DWCi_ClearOwnAID(void);
void DWCi_SetMatchStatus(s32);

/* A 64-bit tick, cleared as two words of the same control block. */
#define CLEAR_TICK(field)          \
    match = DWCi_GetMatchCnt();    \
    match->field[0] = 0;           \
    match->field[1] = 0

/* Sets the matchmaking back: wholly (0), to begin again (1), or to go on
 * with the players that are there (2). */
void DWCi_ResetMatchParam(s32 level) {
    MatchControl *match;
    MatchControl *cookieMatch;
    MatchControl *countMatch;

    DWCi_GetMatchCnt()->gt2ConnectCount = 0;
    DWCi_GetMatchCnt()->natNegRecvCount = 0;
    cookieMatch = DWCi_GetMatchCnt();
    cookieMatch->natNegCookieRandom = (s16) DWCi_GetMathRand32(0x10000);
    DWCi_GetMatchCnt()->natNegLastCookie = 0;
    CLEAR_TICK(natNegFailedTime);
    CLEAR_TICK(natNegFinishTime);
    DWCi_GetMatchCnt()->clientLinkProgress = 0;
    DWCi_GetMatchCnt()->cancelState = 0;
    DWCi_GetMatchCnt()->scReserveRetryCount = 0;
    DWCi_GetMatchCnt()->synResendCount = 0;
    DWCi_GetMatchCnt()->cancelSynResendCount = 0;
    DWCi_GetMatchCnt()->reserveWaitCount = 0;
    DWCi_GetMatchCnt()->closeState = 0;
    DWCi_GetMatchCnt()->cancelBaseLatency = 0;
    DWCi_GetMatchCnt()->searchPort = 0;
    DWCi_GetMatchCnt()->searchIp = 0;
    CLEAR_TICK(lastSynSent);
    CLEAR_TICK(closedTime);
    MIi_CpuClear32(0, &DWCi_GetMatchCnt()->command, sizeof(MatchCommand));
    if (level == 2) {
        countMatch = DWCi_GetMatchCnt();
        countMatch->natNegFinishCount = DWCi_GetMatchCnt()->connectionCount;
        if (DWCi_GetMatchCnt()->matchType == MATCH_TYPE_SC_CLIENT) {
            DWCi_SetMatchStatus(MATCH_STATE_CL_WAITING);
            return;
        }
        if (DWCi_GetMatchCnt()->matchType != MATCH_TYPE_SC_SERVER) {
            return;
        }
        DWCi_SetMatchStatus(MATCH_STATE_SV_WAITING);
        return;
    }
    DWCi_GetMatchCnt()->connectionCount = 0;
    DWCi_GetMatchCnt()->validConnectionCount = 0;
    DWCi_GetMatchCnt()->natNegFinishCount = 0;
    DWCi_GetMatchCnt()->isReserved = 0;
    DWCi_GetMatchCnt()->reservedProfileId = 0;
    DWCi_GetMatchCnt()->serverUpdateFlag = 0;
    DWCi_GetMatchCnt()->friendNo = 0;
    DWCi_GetMatchCnt()->baseLatency = 0;
    DWCi_GetMatchCnt()->commandResendFlag = 0;
    CLEAR_TICK(commandResendTick);
    DWCi_GetMatchCnt()->commandTimeout = 0;
    CLEAR_TICK(commandTimeoutStart);
    DWCi_GetMatchCnt()->synAckBits = 0;
    DWCi_GetMatchCnt()->requestProfileId = 0;
    DWCi_GetMatchCnt()->priorProfileId = 0;
    DWCi_GetMatchCnt()->validAidBits = 0;
    DWCi_ClearOwnAID();
    MIi_CpuClear32(0, DWCi_GetMatchCnt()->serverIps, 0x80);
    MIi_CpuClear16(0, DWCi_GetMatchCnt()->serverPorts, 0x40);
    MIi_CpuClear32(0, DWCi_GetMatchCnt()->serverProfileIds, 0x80);
    MIi_CpuClear32(0, &DWCi_GetMatchCnt()->natNeg, sizeof(NatNegInfo));
    MIi_CpuClear32(0, DWCi_GetMatchCnt()->ips, 0x80);
    MIi_CpuClear16(0, DWCi_GetMatchCnt()->ports, 0x40);
    MI_CpuFill8((u32) DWCi_GetMatchCnt()->aids, 0, 0x20U);
    MIi_CpuClear32(0, DWCi_GetMatchCnt()->serverDataBackup, 0x84);
    if (level == 1) {
        if (DWCi_GetMatchCnt()->matchType == MATCH_TYPE_ANYBODY) {
            DWCi_SetMatchStatus(MATCH_STATE_CL_SEARCH_HOST);
            return;
        }
        if (DWCi_GetMatchCnt()->matchType != MATCH_TYPE_FRIEND) {
            return;
        }
        DWCi_SetMatchStatus(MATCH_STATE_CL_WAIT_RESV);
        return;
    }
    DWCi_GetMatchCnt()->matchType = MATCH_TYPE_ANYBODY;
    DWCi_GetMatchCnt()->wantedCount = 0;
    DWCi_GetMatchCnt()->qr2ShutdownFlag = 0;
    DWCi_GetMatchCnt()->eventProfileId = 0;
    DWCi_GetMatchCnt()->distantFriend = 0;
    DWCi_GetMatchCnt()->stopScFlag = 0;
    DWCi_GetMatchCnt()->clientWaitTimeouts = 0;
    CLEAR_TICK(clientWaitTime);
    DWCi_GetMatchCnt()->newClientCallback = 0;
    DWCi_GetMatchCnt()->newClientParam = 0;
}
