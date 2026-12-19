/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_RefreshFriendListAll ov030_02219dd0_usa_recovered_locals
#define gFriendState target_02252a08
#define DWCi_GetProfileIDFromList target_022196bc
#define DWC_GetFriendDataType target_02244edc
#define DWCi_SetBuddyFriendData target_02244f24
#define DWCi_Acc_SetFlag4 target_02244fa0
#define DWC_SetGsProfileId target_02245758
#define DWCi_DeleteFriendFromList target_02219cb4
#define DWC_IsBuddyFriendData target_02244e10
#define DWCi_Acc_IsBuddyData target_02244e40
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_SetBuddyFriendData();
void DWCi_Acc_SetFlag4();
void DWC_SetGsProfileId();
extern FriendState gFriendState;
extern s32 DWCi_DeleteFriendFromList();
s32 DWCi_GetProfileIDFromList();
s32 DWC_IsBuddyFriendData();
s32 DWCi_Acc_IsBuddyData();
s32 DWC_GetFriendDataType();

/* Friends are 0xC bytes; the addresses are kept as numbers. */
#define LISTED_FRIEND(offset) ((s32) gFriendState.control->friends + (offset))

/* Removes friends that are in the list twice, keeping what is known about
 * them. Returns the last entry with the profile id asked for, or -1. */
s32 DWCi_RefreshFriendListAll(s32 friendsArg, s32 countArg, s32 wantedArg) {
    s32 found;
    s32 typeFriend;            /* entry i, as is friendData */
    s32 wantedId;
    s32 friends;
    s32 profileId;
    s32 i;
    s32 j;
    s32 friendData;
    s32 offset;
    s32 count;
    s32 otherFriend;           /* entry j */
    FriendState *state;

    count = countArg;
    friends = friendsArg;
    wantedId = wantedArg;
    found = -1;
    i = 0;
    if (count > 0) {
        offset = 0;
        typeFriend = friends;
        friendData = friends;
        do {
            profileId = DWCi_GetProfileIDFromList(i);
            if (profileId != 0) {
                j = i + 1;
                if (profileId == wantedId) {
                    found = i;
                }
                if (j < count) {
                    otherFriend = (j * 0xC) + friends;
                    state = &gFriendState;
                    do {
                        if (profileId == DWCi_GetProfileIDFromList(j)) {
                            if ((DWC_GetFriendDataType(typeFriend) == FRIEND_DATA_FRIEND_KEY) &&
                                (DWC_GetFriendDataType(otherFriend) == FRIEND_DATA_PROFILE_ID)) {
                                DWC_SetGsProfileId(friendData, profileId);
                            }
                            if (DWCi_Acc_IsBuddyData(otherFriend) != 0) {
                                DWCi_SetBuddyFriendData(friendData);
                                if (DWC_IsBuddyFriendData(LISTED_FRIEND(offset)) != 0) {
                                    DWCi_Acc_SetFlag4(LISTED_FRIEND(offset), 1);
                                }
                            }
                            DWCi_DeleteFriendFromList(friends, j, i);
                            gFriendState.control->changed = 1;
                        }
                        otherFriend += 0xC;
                        j += 1;
                    } while (j < count);
                }
            }
            i += 1;
            typeFriend += 0xC;
            friendData += 0xC;
            offset += 0xC;
        } while (i < count);
    }
    return found;
}
