/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_CheckResvCommand ov030_0221e518_usa_Function
#define DWCi_GetMatchCnt target_02221b20
#define gpIsBuddy target_0205dd50
#define DWCi_GetFriendListIndex target_02219704
#define gMatchState target_02252a1c
#define DWCi_GetAIDFromProfileID target_022209f4
#define DWCi_IsFriendByIdxList target_02220984
#define qr2_send_statechanged target_02071188
#define DWCi_CancelReservation target_0221eff0
#define DWCi_HandleMatchCommandError target_0221ea68
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
int DWCi_GetAIDFromProfileID(int, int);
MatchControl *DWCi_GetMatchCnt(void);
int gpIsBuddy(void **, int);
int DWCi_GetFriendListIndex(int);
int DWCi_IsFriendByIdxList(int);
void qr2_send_statechanged(void *);
void DWCi_CancelReservation(int);
int DWCi_HandleMatchCommandError(void);
extern MatchState gMatchState;
}

/* A field of GameSpy's qr2 object: whether the server asks this DS's keys. */
#define QR2_FIELD_B4(qr2) (*(int *)((u8 *)(qr2) + 0xb4))

/* Decides on somebody's wish to connect (ip and port are his): MATCH_COMMAND_
 * RESV_OK, RESV_DENY, RESV_WAIT (not ready yet) or SC_CONN_BLOCK; 0xFF to
 * ignore it. When two DSes ask each other, the one with the lower profile id
 * gives way; force and priorProfileId overrule that. */
extern "C" int DWCi_CheckResvCommand(int profileId, int ip, int port, int matchType, int force) {
    if (DWCi_GetAIDFromProfileID(profileId, 0) != 0xff)
        return 0xff;
    int result;
    MatchControl *match;
    MatchControl *match2;
    switch (DWCi_GetMatchCnt()->matchType) {
    case MATCH_TYPE_FRIEND:
        if (gpIsBuddy(DWCi_GetMatchCnt()->gpConnection, profileId) == 0 || DWCi_GetFriendListIndex(profileId) == -1) {
            result = 0xff;
            break;
        }
        if (DWCi_IsFriendByIdxList(profileId) == 0) {
            result = MATCH_COMMAND_RESV_DENY;
            break;
        }
        // fall through
    case MATCH_TYPE_ANYBODY: {
        if (matchType == DWCi_GetMatchCnt()->matchType && DWCi_GetMatchCnt()->cancelState == 0) {
            match = DWCi_GetMatchCnt();
            match2 = DWCi_GetMatchCnt();
            if (match->natNegFinishCount != match2->wantedCount) {
                if (DWCi_GetMatchCnt()->isReserved == 0)
                    goto proceed;
                match = DWCi_GetMatchCnt();
                match2 = DWCi_GetMatchCnt();
                if (match->reservedProfileId != match2->profileId)
                    goto proceed;
            }
        }
        result = MATCH_COMMAND_RESV_DENY;
        if (DWCi_GetMatchCnt()->matchType == MATCH_TYPE_ANYBODY &&
            QR2_FIELD_B4(DWCi_GetMatchCnt()->qr2) == 0 &&
            DWCi_GetMatchCnt()->isReserved != 0) {
            match = DWCi_GetMatchCnt();
            match2 = DWCi_GetMatchCnt();
            if (match->reservedProfileId == match2->profileId)
                qr2_send_statechanged(DWCi_GetMatchCnt()->qr2);
        }
        break;
    proceed:
        if ((DWCi_GetMatchCnt()->state != MATCH_STATE_CL_SEARCH_HOST && DWCi_GetMatchCnt()->state != MATCH_STATE_CL_WAIT_RESV) ||
            (DWCi_GetMatchCnt()->publicIp == 0 && DWCi_GetMatchCnt()->publicPort == 0) ||
            (ip == 0 && port == 0)) {
            result = MATCH_COMMAND_RESV_WAIT;
            break;
        }
        if (DWCi_GetMatchCnt()->requestProfileId == 0) {
            result = MATCH_COMMAND_RESV_OK;
            break;
        }
        if (profileId == DWCi_GetMatchCnt()->requestProfileId) {
            if (force != 0 ||
                (DWCi_GetMatchCnt()->profileId < profileId && profileId != DWCi_GetMatchCnt()->priorProfileId))
                result = MATCH_COMMAND_RESV_OK;
            else
                result = 0xff;
            break;
        }
        if (force == 0 &&
            (DWCi_GetMatchCnt()->profileId >= profileId || DWCi_GetMatchCnt()->priorProfileId != 0)) {
            result = MATCH_COMMAND_RESV_DENY;
            break;
        }
        DWCi_CancelReservation(DWCi_GetMatchCnt()->requestProfileId);
        if (DWCi_HandleMatchCommandError() != 0)
            return 0xff;
        result = MATCH_COMMAND_RESV_OK;
        break;
    }
    case MATCH_TYPE_SC_SERVER:
        if (gpIsBuddy(DWCi_GetMatchCnt()->gpConnection, profileId) == 0 || DWCi_GetFriendListIndex(profileId) == -1) {
            result = 0xff;
            break;
        }
        if (matchType != MATCH_TYPE_SC_CLIENT) {
            result = MATCH_COMMAND_RESV_DENY;
            break;
        }
        match = DWCi_GetMatchCnt();
        match2 = DWCi_GetMatchCnt();
        if (match->natNegFinishCount == match2->wantedCount) {
            result = MATCH_COMMAND_RESV_DENY;
            break;
        }
        if (gMatchState.scConnectBlock == 1 && gMatchState.scConnectBlocked == 1) {
            result = MATCH_COMMAND_SC_CONN_BLOCK;
            break;
        }
        if (DWCi_GetMatchCnt()->state == MATCH_STATE_SV_WAITING &&
            (DWCi_GetMatchCnt()->publicIp != 0 || DWCi_GetMatchCnt()->publicPort != 0) &&
            (ip != 0 || port != 0))
            result = MATCH_COMMAND_RESV_OK;
        else
            result = MATCH_COMMAND_RESV_WAIT;
        break;
    }
    return result;
}
