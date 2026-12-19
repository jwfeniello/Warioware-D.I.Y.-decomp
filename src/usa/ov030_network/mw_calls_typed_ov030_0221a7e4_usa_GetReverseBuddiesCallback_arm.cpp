/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GetReverseBuddiesCallback ov030_0221a7e4_usa_GetReverseBuddiesCallback
#define gFriendState target_02252a08
#define DWCi_EndUpdateServers target_02219c7c
#define DWCi_Acc_IsBuddyFlag target_02244ea4
#define DWCi_Acc_SetBuddyFlag target_02244f70
#define DWC_IsBuddyFriendData target_02244e10
#define DWCi_Acc_SetFlag4 target_02244fa0
#define DWC_Free target_02215c0c
#define DWC_GetFriendDataType target_02244edc
#define DWCi_GetUserData target_02218530
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
#include "wwdiy/dwc_core.h"

struct ReverseBuddy {
  int profileId;
  char unused[24];
};

struct ReverseBuddies {
  int error, count;
  ReverseBuddy *list;
};

extern "C" {
extern FriendState gFriendState;
void DWC_Free(int, void *, int);
void DWCi_EndUpdateServers();
int DWC_GetFriendDataType(DwcFriendData *);
void *DWCi_GetUserData();
int DWC_GetGsProfileId(void *, DwcFriendData *);
int DWCi_Acc_IsBuddyFlag(DwcFriendData *);
void DWCi_Acc_SetBuddyFlag(DwcFriendData *, int);
int DWC_IsBuddyFriendData(DwcFriendData *);
void DWCi_Acc_SetFlag4(DwcFriendData *, int);
}

#define FRIEND(index) (gFriendState.control->friends + (index))

/* Who of the friends has this DS on his own list: marks or unmarks them,
 * and ends the update. */
extern "C" void DWCi_GetReverseBuddiesCallback(void *connection, ReverseBuddies *found) {
  if (gFriendState.control->profileIds) {
    DWC_Free(4, gFriendState.control->profileIds, 0);
    gFriendState.control->profileIds = 0;
  }
  if (found->error) {
    DWCi_EndUpdateServers();
    return;
  }
  for (int i = 0; i < gFriendState.control->friendCount; ++i) {
    if (DWC_GetFriendDataType(FRIEND(i)) != FRIEND_DATA_PROFILE_ID)
      continue;
    int j;
    for (j = 0; j < found->count; ++j) {
      if (found->list[j].profileId == DWC_GetGsProfileId(DWCi_GetUserData(), FRIEND(i))) {
        if (!DWCi_Acc_IsBuddyFlag(FRIEND(i))) {
          gFriendState.control->changed = 1;
          DWCi_Acc_SetBuddyFlag(FRIEND(i), 1);
          if (DWC_IsBuddyFriendData(FRIEND(i)))
            DWCi_Acc_SetFlag4(FRIEND(i), 1);
        }
        break;
      }
    }
    if (j == found->count && DWCi_Acc_IsBuddyFlag(FRIEND(i)) == 1) {
      gFriendState.control->changed = 1;
      DWCi_Acc_SetBuddyFlag(FRIEND(i), 0);
    }
    if (DWC_IsBuddyFriendData(FRIEND(i)))
      DWCi_Acc_SetFlag4(FRIEND(i), 1);
  }
  DWCi_EndUpdateServers();
}
