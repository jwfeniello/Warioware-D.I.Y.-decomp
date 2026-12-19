/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_ProcessFriendsMatch ov030_0221735c_usa_ProcessFriendsMatch
#define gDwcControl target_02252874
#define dwc_main_DWCi_HandleGPError target_02217bc8
#define gpSetCallback target_0205d4f0
#define DWCi_MatchProcess target_0221adbc
#define DWCi_FriendProcess target_022191a8
#define DWCi_StopLogin target_0221854c
#define DWC_UpdateConnection target_02216518
#define DWCi_IsError target_02215b50
#define GSIAvailableCheckThink target_020514c0
#define DWCs_ForceShutdown target_02217b44
#define DWCi_SetState target_02217b48
#define DWCi_LoginAsync target_02218400
#define DWCi_LoginProcess target_02218438
#define DWCi_TransportProcess target_022220b8
#define qr2_shutdown target_020711e4
#define DWCi_GPErrorCallback target_02217e30
#define DWCi_GPRecvBuddyMessageCallback target_02217e68
#define DWCi_GPRecvBuddyAuthCallback target_02219608
#define DWCi_GPRecvBuddyRequestCallback target_022195bc
#define DWCi_GPRecvBuddyStatusCallback target_02219638
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" DwcControl *gDwcControl;
extern "C" int DWC_UpdateConnection(), DWCi_IsError(), GSIAvailableCheckThink(),
    dwc_main_DWCi_HandleGPError(int), target_0205d470(void *, int, int, int),  /* gpInitialize */
    gpSetCallback(void *, int, void *, int);
extern "C" void DWCs_ForceShutdown(), DWCi_SetState(int), DWCi_LoginAsync(),
    DWCi_StopLogin(int, int), DWCi_LoginProcess(), DWCi_FriendProcess(),
    DWCi_MatchProcess(int), DWCi_TransportProcess(), qr2_shutdown(void *);
extern "C" u8 DWCi_GPErrorCallback[], DWCi_GPRecvBuddyMessageCallback[], DWCi_GPRecvBuddyAuthCallback[],
    DWCi_GPRecvBuddyRequestCallback[], DWCi_GPRecvBuddyStatusCallback[];

/* To be called each frame: runs the part of the friends match service that
 * the state asks for. The login begins once GameSpy says that the game's
 * service is available. */
extern "C" void DWC_ProcessFriendsMatch() {
  if (DWC_UpdateConnection())
    DWCs_ForceShutdown();
  if (!gDwcControl || !gDwcControl->state || DWCi_IsError())
    return;
  switch (gDwcControl->state) {
  case DWC_STATE_AVAILABLE_CHECK:
    switch (GSIAvailableCheckThink()) {
    case 1:
      if (dwc_main_DWCi_HandleGPError(target_0205d470(&gDwcControl->gpConnection,
                                          gDwcControl->login.productId, 16, 11)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_ERROR, DWCi_GPErrorCallback, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_MESSAGE, DWCi_GPRecvBuddyMessageCallback, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_AUTH, DWCi_GPRecvBuddyAuthCallback, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_REQUEST, DWCi_GPRecvBuddyRequestCallback, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_STATUS, DWCi_GPRecvBuddyStatusCallback, 0)))
        return;
      DWCi_SetState(DWC_STATE_LOGIN);
      DWCi_LoginAsync();
      break;
    case 2:
      DWCi_StopLogin(DWC_ERROR_AUTH_OUT_OF_SERVICE, -20110);
      return;
    case 3:
      DWCi_StopLogin(DWC_ERROR_AUTH_STOP_SERVICE, -20101);
      return;
    }
    break;
  case DWC_STATE_LOGIN:
    DWCi_LoginProcess();
    break;
  case DWC_STATE_ONLINE:
  case DWC_STATE_UPDATE_SERVERS:
    DWCi_FriendProcess();
    DWCi_MatchProcess(0);
    break;
  case DWC_STATE_MATCHING:
    DWCi_MatchProcess(1);
    DWCi_FriendProcess();
    break;
  case DWC_STATE_CONNECTED:
    DWCi_TransportProcess();
    DWCi_FriendProcess();
    if (((volatile DwcControl *)gDwcControl)->match.matchType == MATCH_TYPE_SC_SERVER ||
        ((volatile DwcControl *)gDwcControl)->match.matchType == MATCH_TYPE_SC_CLIENT)
      DWCi_MatchProcess(1);
    else if (gDwcControl->gt2Socket)
      DWCi_MatchProcess(0);
    break;
  }
  if (gDwcControl->match.qr2ShutdownFlag == 1) {
    if (gDwcControl->match.qr2) {
      qr2_shutdown(gDwcControl->match.qr2);
      gDwcControl->match.qr2 = 0;
    }
    gDwcControl->match.qr2ShutdownFlag = 0;
  }
}
