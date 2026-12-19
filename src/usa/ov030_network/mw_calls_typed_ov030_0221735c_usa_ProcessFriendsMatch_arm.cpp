/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_ProcessFriendsMatch ov030_0221735c_usa_ProcessFriendsMatch
#define dwc_main_DWCi_HandleGPError target_02217bc8
#define gpSetCallback target_0205d4f0
#define DWCi_MatchProcess target_0221adbc
#define FriendProcess target_022191a8
#define DWCi_StopLogin target_0221854c
#define DWC_UpdateConnection target_02216518
#define DWCi_IsError target_02215b50
#define GSIAvailableCheckThink target_020514c0
#define DWCi_LoginProcess target_02218438
#define TransportProcess target_022220b8
#define qr2_shutdown target_020711e4
#define RecvBuddyMessage target_02217e68
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_02252874;
extern "C" int DWC_UpdateConnection(), DWCi_IsError(), GSIAvailableCheckThink(),
    dwc_main_DWCi_HandleGPError(int), target_0205d470(void *, int, int, int),
    gpSetCallback(void *, int, void *, int);
extern "C" void target_02217b44(), target_02217b48(int), target_02218400(),
    DWCi_StopLogin(int, int), DWCi_LoginProcess(), FriendProcess(),
    DWCi_MatchProcess(int), TransportProcess(), qr2_shutdown(void *);
extern "C" u8 target_02217e30[], RecvBuddyMessage[], target_02219608[],
    target_022195bc[], target_02219638[];
extern "C" void DWC_ProcessFriendsMatch() {
  if (DWC_UpdateConnection())
    target_02217b44();
  if (!target_02252874 || !*(int *)(target_02252874 + 0x24) ||
      DWCi_IsError())
    return;
  switch (*(int *)(target_02252874 + 0x24)) {
  case 1:
    switch (GSIAvailableCheckThink()) {
    case 1:
      if (dwc_main_DWCi_HandleGPError(target_0205d470(target_02252874 + 0x1c,
                                          *(int *)(target_02252874 + 0xa0), 16,
                                          11)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(target_02252874 + 0x1c, 0, target_02217e30, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(target_02252874 + 0x1c, 3, RecvBuddyMessage, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(target_02252874 + 0x1c, 7, target_02219608, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(target_02252874 + 0x1c, 1, target_022195bc, 0)))
        return;
      if (dwc_main_DWCi_HandleGPError(
              gpSetCallback(target_02252874 + 0x1c, 2, target_02219638, 0)))
        return;
      target_02217b48(2);
      target_02218400();
      break;
    case 2:
      DWCi_StopLogin(3, -20110);
      return;
    case 3:
      DWCi_StopLogin(4, -20101);
      return;
    }
    break;
  case 2:
    DWCi_LoginProcess();
    break;
  case 3:
  case 4:
    FriendProcess();
    DWCi_MatchProcess(0);
    break;
  case 5:
    DWCi_MatchProcess(1);
    FriendProcess();
    break;
  case 6:
    TransportProcess();
    FriendProcess();
    if (((volatile u8 *)target_02252874)[0x38d] == 2 ||
        ((volatile u8 *)target_02252874)[0x38d] == 3)
      DWCi_MatchProcess(1);
    else if (*(void **)target_02252874)
      DWCi_MatchProcess(0);
    break;
  }
  if (target_02252874[0x390] == 1) {
    if (*(void **)(target_02252874 + 0x388)) {
      qr2_shutdown(*(void **)(target_02252874 + 0x388));
      *(void **)(target_02252874 + 0x388) = 0;
    }
    target_02252874[0x390] = 0;
  }
}
