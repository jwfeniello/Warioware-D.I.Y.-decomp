#include "wwdiy/dwc_core.h"

extern "C" {
MatchControl *DWCi_GetMatchCnt(void);
u64 OS_GetTick(void);
int DWCi_GetUserData(void);
int DWC_GetGsProfileId(int, int);
int DWCi_Acc_IsValidFriendData(int);
int gpGetBuddyIndex(void **, int, int *);
int gpGetBuddyStatus(void **, int, GpBuddyStatus *);
int DWC_GetCommonValueString(const char *, char *, char *, int);
long strtoul(const char *, char **, int);
int DWCi_SendResvCommand(int, int);
extern char target_0225085c[];                                 /* "VER" */
extern char DWCi_SendResvCommandToFriend_data_02250854[];      /* "FME" */
extern char DWCi_SendResvCommandToFriend_data_02250858[];      /* "MDF" */
}

/* Goes on through the friends to play with and asks the next one who is
 * looking for a friends' match (status 4) of the same version and size for a
 * connection; one round without any: tries again in 3 seconds. With
 * sameAgain it begins at the friend asked last. */
extern "C" int DWCi_SendResvCommandToFriend(int later, int sameAgain, int deniedId) {
    int profileId;
    int looped;
    int start;
    int first;
    int i;
    GpBuddyStatus status;
    char version[12];
    char playersWanted[4];
    int buddyIndex;
    char mdf[4];

    if (sameAgain != 0) {
        start = DWCi_GetMatchCnt()->friendNo;
    } else if (DWCi_GetMatchCnt()->friendNo >= DWCi_GetMatchCnt()->friendIndexCount - 1) {
        start = 0;
    } else {
        start = DWCi_GetMatchCnt()->friendNo + 1;
    }
    looped = 0;
    first = sameAgain == 0;
    for (;;) {
        if (first || looped) {
            DWCi_GetMatchCnt()->friendNo++;
            if (DWCi_GetMatchCnt()->friendNo >= DWCi_GetMatchCnt()->friendIndexCount)
                DWCi_GetMatchCnt()->friendNo = 0;
        }
        if (looped && start == DWCi_GetMatchCnt()->friendNo) {
            DWCi_GetMatchCnt()->commandTimeout = 3000;
            *(u64 *)DWCi_GetMatchCnt()->commandTimeoutStart = OS_GetTick();
            DWCi_GetMatchCnt()->commandResendFlag = 0;
            return 0;
        }
        looped = 1;
        profileId = DWC_GetGsProfileId(
            DWCi_GetUserData(),
            (int)&DWCi_GetMatchCnt()->friends[DWCi_GetMatchCnt()->friendIndexes[DWCi_GetMatchCnt()->friendNo]]);
        if (profileId == 0 || profileId == -1)
            continue;
        if (DWCi_Acc_IsValidFriendData(
                (int)&DWCi_GetMatchCnt()->friends[DWCi_GetMatchCnt()->friendIndexes[DWCi_GetMatchCnt()->friendNo]]) == 0)
            continue;
        for (i = 1; i <= DWCi_GetMatchCnt()->connectionCount; i++) {
            if (profileId == DWCi_GetMatchCnt()->serverProfileIds[i])
                break;
        }
        if (i <= DWCi_GetMatchCnt()->connectionCount)
            continue;
        int error = gpGetBuddyIndex(DWCi_GetMatchCnt()->gpConnection, profileId, &buddyIndex);
        error |= gpGetBuddyStatus(DWCi_GetMatchCnt()->gpConnection, buddyIndex, &status);
        if (error != 0 || status.status != FRIEND_STATUS_MATCH_FRIEND)
            continue;
        int versionLength = DWC_GetCommonValueString(target_0225085c, version, status.statusString, '/');
        int wantedLength = DWC_GetCommonValueString(DWCi_SendResvCommandToFriend_data_02250854, playersWanted, status.statusString, '/');
        int mdfLength = DWC_GetCommonValueString(DWCi_SendResvCommandToFriend_data_02250858, mdf, status.statusString, '/');
        if (versionLength <= 0 || wantedLength <= 0 || mdfLength <= 0)
            continue;
        if (strtoul(version, 0, 10) != 3)
            continue;
        int wanted = strtoul(playersWanted, 0, 10);
        if (wanted != DWCi_GetMatchCnt()->wantedCount)
            continue;
        if (profileId == deniedId)
            later = 1;
        return DWCi_SendResvCommand(profileId, later);
    }
}
