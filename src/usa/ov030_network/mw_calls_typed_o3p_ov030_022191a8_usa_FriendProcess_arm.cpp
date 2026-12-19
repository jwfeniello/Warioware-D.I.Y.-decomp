/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_FriendProcess ov030_022191a8_usa_FriendProcess
#define gFriendState target_02252a08
#define DWCi_GPProcess target_022198f0
#define DWC_GetFriendDataType target_02244edc
#define DWCi_GetReverseBuddiesCallback target_0221a7e4
#define DWCi_IsError target_02215b50
#define DWCi_GetPersCallbackLevel target_0221a7a8
#define IsStatsConnected target_0206a8a0
#define PersistThink target_0206a8c0
#define CloseStatsConnection target_0206a830
#define DWCi_UpdateFriendReq target_022199ac
#define DWCi_EndUpdateServers target_02219c7c
#define DWC_Alloc target_02215bc8
#define DWCi_StopFriendProcess target_02219534
#define DWCi_GetUserData target_02218530
#define DWC_GetGsProfileId target_02245634
#define gpGetReverseBuddiesList target_0205e0f0
#define DWCi_HandleFriendGPError target_0221a00c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern FriendState gFriendState;
extern char DWCi_GetReverseBuddiesCallback[];
int DWCi_IsError();
int DWCi_GPProcess();
int DWCi_GetPersCallbackLevel();
int IsStatsConnected();         /* whether the statistics connection is open */
void PersistThink();
void CloseStatsConnection();        /* closes it */
void DWCi_UpdateFriendReq(DwcFriendData *, int);
int DWC_GetFriendDataType(DwcFriendData *);
void DWCi_EndUpdateServers();
int *DWC_Alloc(int, int);
void DWCi_StopFriendProcess(int, int);
void *DWCi_GetUserData();
int DWC_GetGsProfileId(void *, DwcFriendData *);
int gpGetReverseBuddiesList(void **, int *, int, int, char *, int);
int DWCi_HandleFriendGPError(int);
}

#define CONNECTED (gFriendState.control->gpConnection && *gFriendState.control->gpConnection)

/* Runs GameSpy's buddy service. During an update it sends the requests for
 * the friends that are no buddies yet, a few frames apart, then asks which
 * of them have this DS on their own list. */
extern "C" void DWCi_FriendProcess() {
  if (!gFriendState.control || DWCi_IsError())
    return;
  if (!gFriendState.control->friends) {
    if (CONNECTED)
      DWCi_GPProcess();
    return;
  }
  if (DWCi_GetPersCallbackLevel() || IsStatsConnected()) {
    gFriendState.persThinking = 1;
    gFriendState.persCloseRequested = 0;
    PersistThink();
    gFriendState.persThinking = 0;
    if (gFriendState.persCloseRequested == 1) {
      gFriendState.persCloseRequested = 0;
      CloseStatsConnection();
    }
  }
  if (CONNECTED) {
    if (DWCi_GPProcess() || !gFriendState.control->state)
      return;
    if (gFriendState.control->friends && gFriendState.control->updateState != 3 &&
        gFriendState.control->gpProcessCount > 7) {
      if (gFriendState.control->updateState <= 1)
        DWCi_UpdateFriendReq(gFriendState.control->friends, gFriendState.control->friendCount);
      if (gFriendState.control->updateIndex >= gFriendState.control->friendCount) {
        gFriendState.control->updateState = 3;
        gFriendState.control->updatesDone++;
      }
    }
  }
  if (gFriendState.control->updatesDone < 2)
    return;
  if (CONNECTED) {
    int i, next = 0, count = 0;
    for (i = 0; i < gFriendState.control->friendCount; i++)
      if (DWC_GetFriendDataType(&gFriendState.control->friends[i]) == FRIEND_DATA_PROFILE_ID)
        ++count;
    if (!count) {
      gFriendState.control->updatesDone = 0;
      DWCi_EndUpdateServers();
      return;
    }
    gFriendState.control->profileIds = DWC_Alloc(4, count * 4);
    if (!gFriendState.control->profileIds) {
      DWCi_StopFriendProcess(DWC_ERROR_FATAL, -70001);
      return;
    }
    for (i = 0; i < gFriendState.control->friendCount; i++)
      if (DWC_GetFriendDataType(&gFriendState.control->friends[i]) == FRIEND_DATA_PROFILE_ID) {
        int profileId = DWC_GetGsProfileId(DWCi_GetUserData(), &gFriendState.control->friends[i]);
        gFriendState.control->profileIds[next] = profileId;
        ++next;
      }
    if (DWCi_HandleFriendGPError(gpGetReverseBuddiesList(gFriendState.control->gpConnection,
                                        gFriendState.control->profileIds, count, 0,
                                        DWCi_GetReverseBuddiesCallback, 0)))
      return;
  }
  gFriendState.control->updatesDone = 0;
}
