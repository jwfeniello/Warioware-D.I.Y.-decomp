#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"

extern "C" {
extern FriendState gFriendState;
int DWC_GetFriendDataType(DwcFriendData *);
void DWC_LoginIdToUserName(void *, DwcFriendData *, char *);
int strcmp(char *, char *);
void DWC_SetGsProfileId(DwcFriendData *, int);
void DWCi_SetBuddyFriendData(DwcFriendData *);
int DWC_IsBuddyFriendData(DwcFriendData *);
void DWCi_Acc_SetFlag4(DwcFriendData *, int);
int DWC_GetGsProfileId(void *, DwcFriendData *);
int DWCi_Acc_IsBuddyData(DwcFriendData *);
int DWCi_RefreshFriendListAll(DwcFriendData *, int, int);
void DWCi_Acc_SetBuddyFlag(DwcFriendData *, int);
void DWCi_CallBuddyFriendCallback(int);
}

#define FRIEND(index) (&gFriendState.control->friends[index])

/* The profile of somebody who accepted this DS as a buddy: his entry in the
 * list is marked, and the game's callback is called if that is new. */
extern "C" void DWCi_GPGetInfoCallback_RecvAuthMessage(void *connection, GpInfo *info) {
  int i, changed = 0, already = 0;
  char userName[24];
  if (info->result)
    return;
  for (i = 0; i < gFriendState.control->friendCount; i++) {
    if (DWC_GetFriendDataType(FRIEND(i)) == FRIEND_DATA_LOGIN_ID) {
      DWC_LoginIdToUserName(DWCi_GetUserData(), FRIEND(i), userName);
      if (!strcmp(userName, info->userName)) {
        DWC_SetGsProfileId(FRIEND(i), info->profileId);
        DWCi_SetBuddyFriendData(FRIEND(i));
        if (DWC_IsBuddyFriendData(FRIEND(i)))
          DWCi_Acc_SetFlag4(FRIEND(i), 1);
        changed = 1;
      }
    } else if (DWC_GetFriendDataType(FRIEND(i)) == FRIEND_DATA_PROFILE_ID ||
               DWC_GetFriendDataType(FRIEND(i)) == FRIEND_DATA_FRIEND_KEY) {
      if (info->profileId == DWC_GetGsProfileId(DWCi_GetUserData(), FRIEND(i))) {
        if (DWCi_Acc_IsBuddyData(FRIEND(i)) == 1) {
          already = 1;
        } else {
          DWC_SetGsProfileId(FRIEND(i), info->profileId);
          DWCi_SetBuddyFriendData(FRIEND(i));
          if (DWC_IsBuddyFriendData(FRIEND(i)))
            DWCi_Acc_SetFlag4(FRIEND(i), 1);
          changed = 1;
        }
      }
    }
  }
  if (changed) {
    int index = DWCi_RefreshFriendListAll(gFriendState.control->friends,
                                          gFriendState.control->friendCount, info->profileId);
    if (!already) {
      DWCi_Acc_SetBuddyFlag(FRIEND(index), 1);
      if (DWC_IsBuddyFriendData(FRIEND(index)))
        DWCi_Acc_SetFlag4(FRIEND(index), 1);
      DWCi_CallBuddyFriendCallback(index);
    }
    gFriendState.control->changed = 1;
  }
}
