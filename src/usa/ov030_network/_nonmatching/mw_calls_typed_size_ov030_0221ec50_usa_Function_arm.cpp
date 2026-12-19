/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SendResvCommandToFriend ov030_0221ec50_usa_Function
#define DWCi_GetMatchCnt target_02221b20
#define DWC_GetCommonValueString target_02216d20
#define strtoul target_020acf44
#define OS_GetTick target_02094654
#define DWCi_GetUserData target_02218530
#define DWC_GetGsProfileId target_02245634
#define DWCi_Acc_IsValidFriendData target_0224544c
#define gpGetBuddyIndex target_0205dcb0
#define gpGetBuddyStatus target_0205db20
#define DWCi_SendResvCommand target_0221ea94
#define DWCi_SendResvCommandToFriend_data_02250854 target_02250854
#define DWCi_SendResvCommandToFriend_data_02250858 target_02250858
/* NAMES END */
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

// Stack frame layout as retail places it.
struct Frame {
    char mdf[4];
    int buddyIndex;
    char playersWanted[4];
    char version[12];
    GpBuddyStatus status;
};

/* Goes on through the friends to play with and asks the next one who is
 * looking for a friends' match (status 4) of the same version and size for a
 * connection; one round without any: tries again in 3 seconds. With
 * sameAgain it begins at the friend asked last. */
extern "C" int DWCi_SendResvCommandToFriend(int later, int sameAgain, int deniedId) {
    int start;
    if (sameAgain != 0) {
        start = DWCi_GetMatchCnt()->friendNo;
    } else {
        MatchControl *match = DWCi_GetMatchCnt();
        if (match->friendNo >= DWCi_GetMatchCnt()->friendIndexCount - 1)
            start = 0;
        else
            start = DWCi_GetMatchCnt()->friendNo + 1;
    }
    int first = sameAgain == 0;
    int looped = 0;
    for (;;) {
        if (first || looped) {
            DWCi_GetMatchCnt()->friendNo++;
            MatchControl *match = DWCi_GetMatchCnt();
            if (match->friendNo >= DWCi_GetMatchCnt()->friendIndexCount)
                DWCi_GetMatchCnt()->friendNo = 0;
        }
        if (looped && start == DWCi_GetMatchCnt()->friendNo) {
            DWCi_GetMatchCnt()->commandTimeout = 3000;
            MatchControl *match = DWCi_GetMatchCnt();
            *(u64 *)match->commandTimeoutStart = OS_GetTick();
            DWCi_GetMatchCnt()->commandResendFlag = 0;
            return 0;
        }
        looped = 1;
        /* The friend's data: friends[friendIndexes[friendNo]] */
        int userData = DWCi_GetUserData();
        MatchControl *list = DWCi_GetMatchCnt();
        MatchControl *indexes = DWCi_GetMatchCnt();
        MatchControl *current = DWCi_GetMatchCnt();
        int profileId = DWC_GetGsProfileId(userData, (int)list->friends + ((u8 *)indexes)[0x304 + current->friendNo] * 12);
        if (profileId == 0 || profileId == -1)
            continue;
        list = DWCi_GetMatchCnt();
        indexes = DWCi_GetMatchCnt();
        current = DWCi_GetMatchCnt();
        if (DWCi_Acc_IsValidFriendData((int)list->friends + ((u8 *)indexes)[0x304 + current->friendNo] * 12) == 0)
            continue;
        int i;
        for (i = 1; i <= DWCi_GetMatchCnt()->connectionCount; i++) {
            if (profileId == ((MatchControl *)((u8 *)DWCi_GetMatchCnt() + i * 4))->serverProfileIds[0])
                break;
        }
        if (i <= DWCi_GetMatchCnt()->connectionCount)
            continue;
        Frame frame;
        int indexError = gpGetBuddyIndex(DWCi_GetMatchCnt()->gpConnection, profileId, &frame.buddyIndex);
        int statusError = gpGetBuddyStatus(DWCi_GetMatchCnt()->gpConnection, frame.buddyIndex, &frame.status);
        if ((indexError | statusError) != 0 || frame.status.status != FRIEND_STATUS_MATCH_FRIEND)
            continue;
        int versionLength = DWC_GetCommonValueString(target_0225085c, frame.version, frame.status.statusString, '/');
        int wantedLength = DWC_GetCommonValueString(DWCi_SendResvCommandToFriend_data_02250854, frame.playersWanted, frame.status.statusString, '/');
        int mdfLength = DWC_GetCommonValueString(DWCi_SendResvCommandToFriend_data_02250858, frame.mdf, frame.status.statusString, '/');
        if (versionLength <= 0 || wantedLength <= 0 || mdfLength <= 0)
            continue;
        if (strtoul(frame.version, 0, 10) != 3)
            continue;
        int playersWanted = strtoul(frame.playersWanted, 0, 10);
        if (playersWanted != DWCi_GetMatchCnt()->wantedCount)
            continue;
        if (profileId == deniedId)
            later = 1;
        return DWCi_SendResvCommand(profileId, later);
    }
}
