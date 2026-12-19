/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SendResvCommand ov030_0221ea94_usa_SendReservationCommand
#define DWCi_GetMatchCnt target_02221b20
#define OS_GetTick target_02094654
#define str_dwc_pid target_02250898
#define SBServerGetIntValueA target_020737f8
#define SBServerGetPublicInetAddress target_020738a0
#define SBServerGetPublicQueryPort target_020738a8
#define DWCi_SendMatchCommand target_0221d1f8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" u64 OS_GetTick();
extern "C" MatchControl *DWCi_GetMatchCnt();
extern "C" u8 str_dwc_pid[];
extern "C" int target_02074314(void *browser, int index),      /* ServerBrowserGetServer */
    SBServerGetIntValueA(int server, void *key, int missing),
    SBServerGetPublicInetAddress(int server),       /* its public address */
    SBServerGetPublicQueryPort(int server),       /* and port */
    DWCi_SendMatchCommand(int command, int profileId, int ip, int port, void *data, int length);

/* Asks another DS for a connection: the first one that the search found,
 * or a friend. Until this DS knows its own public address, or if it is to
 * be put off, only the time for the next try is noted. */
extern "C" int DWCi_SendResvCommand(int profileId, int later) {
  int data[3], length;
  if (later || (!DWCi_GetMatchCnt()->publicIp && !DWCi_GetMatchCnt()->publicPort)) {
    DWCi_GetMatchCnt()->commandResendFlag = 1;
    *(u64 *)DWCi_GetMatchCnt()->commandResendTick = OS_GetTick();
    DWCi_GetMatchCnt()->serverProfileIds[0] = profileId;
    DWCi_GetMatchCnt()->requestProfileId = 0;
    return 0;
  }
  if (DWCi_GetMatchCnt()->matchType == MATCH_TYPE_ANYBODY) {
    int server = target_02074314(DWCi_GetMatchCnt()->serverBrowser, 0);
    DWCi_GetMatchCnt()->serverProfileIds[0] = SBServerGetIntValueA(server, str_dwc_pid, 0);
    DWCi_GetMatchCnt()->serverIps[0] = SBServerGetPublicInetAddress(server);
    DWCi_GetMatchCnt()->serverPorts[0] = SBServerGetPublicQueryPort(server);
    DWCi_GetMatchCnt()->requestProfileId = DWCi_GetMatchCnt()->serverProfileIds[0];
    length = 1;
  } else {
    if (DWCi_GetMatchCnt()->matchType == MATCH_TYPE_FRIEND)
      DWCi_GetMatchCnt()->serverProfileIds[0] = profileId;
    DWCi_GetMatchCnt()->requestProfileId = profileId;
    data[1] = DWCi_GetMatchCnt()->publicIp;
    data[2] = DWCi_GetMatchCnt()->publicPort;
    length = 3;
  }
  DWCi_GetMatchCnt()->commandTimeout = 6000;
  *(u64 *)DWCi_GetMatchCnt()->commandTimeoutStart = OS_GetTick();
  DWCi_GetMatchCnt()->commandResendFlag = 0;
  int command = DWCi_GetMatchCnt()->priorProfileId ? MATCH_COMMAND_RESV_PRIOR : MATCH_COMMAND_RESERVATION;
  data[0] = DWCi_GetMatchCnt()->matchType;
  return DWCi_SendMatchCommand(command, profileId, DWCi_GetMatchCnt()->serverIps[0],
                         DWCi_GetMatchCnt()->serverPorts[0], data, length);
}
