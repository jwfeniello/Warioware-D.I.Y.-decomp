/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_IsValidAID ov030_02217860_usa_call
#define DWC_GetState ov030_02217898_usa_call
#define DWCi_GetConnectionAID ov030_022179e0_usa_call
#define DWCi_GetConnectionIndex ov030_022179f0_usa_call
#define DWCi_ClearGT2ConnectionList ov030_02217a2c_usa_call
#define DWCi_GetGT2ConnectionByIdx ov030_02217a5c_usa
#define DWCi_GetConnectionInfoByIdx ov030_02217ad4_usa
#define DWCi_ClearOwnAID ov030_02217b2c_usa
#define DWCs_ForceShutdown ov030_02217b44_usa_call
#define DWCi_UpdateServersCallback ov030_02217de8_usa_call
#define DWCi_GPRecvBuddyAuthCallback ov030_02219608_usa_call
#define DWCi_StopResendingMatchCommand ov030_0221be9c_usa_call
#define DWCi_ClearQR2Key ov030_0221bf78_usa_call
#define DWCi_ProcessMatchSCClosing ov030_0221c2e8_usa_call
#define DWCi_GetAllAIDList ov030_0221c57c_usa_call
#define DWCi_GetMatchCnt target_02221b20
#define gDwcControl target_02252874
#define gGt2Connections target_0225287c
#define gConnectionInfo target_022528fc
#define MIi_CpuClear32 target_02095524
#define gpGetInfo target_0205d740
#define qr2_send_statechanged target_02071188
#define DWCi_IsValidAID target_02217ae4
#define DWCi_SetState target_02217b48
#define DWCi_CancelPreConnectedServerProcess target_0221f044
#define DWCi_GPGetInfoCallback_RecvAuthMessage target_0221a554
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern int gpGetInfo();
extern ConnectionInfo *target_0206c9f4();      /* gt2GetConnectionData */
extern int qr2_send_statechanged();
extern int MIi_CpuClear32();
extern int DWCi_IsValidAID();
extern int DWCi_SetState();
extern int DWCi_CancelPreConnectedServerProcess();
extern MatchControl *DWCi_GetMatchCnt();
extern void DWCi_GPGetInfoCallback_RecvAuthMessage();
extern DwcControl *gDwcControl;
extern void *gGt2Connections[DWC_CONNECTION_MAX];
extern ConnectionInfo gConnectionInfo[DWC_CONNECTION_MAX];

/* Whether a player number belongs to somebody connected. */
int DWC_IsValidAID(char aid)
{
  if ( gDwcControl == 0 )
    return 0;
  if ( (gDwcControl->match.validAidBits & (1 << aid)) != 0 )
    return DWCi_IsValidAID();
  return 0;
}

int DWC_GetState(void)
{
  if ( gDwcControl != 0 )
    return gDwcControl->state;
  else
    return 0;
}

/* The player number of a GT2 connection. */
int DWCi_GetConnectionAID(void *connection)
{
  return target_0206c9f4()->aid;
}

/* Its place in the two lists of connections. */
int DWCi_GetConnectionIndex(void *connection)
{
  return target_0206c9f4()->index;
}

int DWCi_ClearGT2ConnectionList(void)
{
  MIi_CpuClear32(0, gGt2Connections, sizeof(gGt2Connections));
  return MIi_CpuClear32(0, gConnectionInfo, sizeof(gConnectionInfo));
}

void **DWCi_GetGT2ConnectionByIdx(u32 index)
{
    return &gGt2Connections[index];
}

ConnectionInfo *DWCi_GetConnectionInfoByIdx(u32 index)
{
    return &gConnectionInfo[index];
}

/* This DS is player 0 again. */
u32 DWCi_ClearOwnAID(void)
{
    DwcControl *control = gDwcControl;
    control->aid = 0;
    return (u32)control;
}

/* Called when the wireless connection was lost; empty in this version. */
void DWCs_ForceShutdown(void)
{
}

/* The friend list was brought up to date: back to the state before, and
 * the game's callback. */
int DWCi_UpdateServersCallback(int error, int changed)
{
  int lastState;

  lastState = gDwcControl->lastState;
  if ( lastState != DWC_STATE_UPDATE_SERVERS )
    DWCi_SetState(lastState);
  return ((int (*)(int, int, void *))gDwcControl->updateCallback)(error, changed, gDwcControl->updateParam);
}

/* Somebody accepted this DS as a buddy: asks for his profile. */
int DWCi_GPRecvBuddyAuthCallback(void *connection, u32 *profileId)
{
  return gpGetInfo(connection, *profileId, 0, 0, DWCi_GPGetInfoCallback_RecvAuthMessage, 0);
}

int DWCi_StopResendingMatchCommand(void)
{
  int result;                  /* the MatchControl */

  DWCi_GetMatchCnt()->command.command = -1;
  result = (int)DWCi_GetMatchCnt();
  ((MatchControl *)result)->command.count = 0;
  return result;
}

/* Publishes that this DS is not reserved and has no negotiations behind it
 * (not while others can join its game). */
int DWCi_ClearQR2Key(void)
{
  int result;

  result = DWCi_GetMatchCnt()->matchType;
  if ( result != MATCH_TYPE_SC_SERVER )
  {
    DWCi_GetMatchCnt()->natNegFinishCount = 0;
    DWCi_GetMatchCnt()->wantedCount = 0;
    return qr2_send_statechanged(DWCi_GetMatchCnt()->qr2);
  }
  return result;
}

int DWCi_ProcessMatchSCClosing(int param)
{
  int result;

  result = DWCi_GetMatchCnt()->closeState;
  if ( result != 2 )
    return DWCi_CancelPreConnectedServerProcess(param);
  return result;
}

/* Gives the list of player numbers; returns how many there are with this DS. */
int DWCi_GetAllAIDList(u8 **aids)
{
  if ( DWCi_GetMatchCnt() == 0 )
    return 0;
  *aids = DWCi_GetMatchCnt()->aids;
  return DWCi_GetMatchCnt()->connectionCount + 1;
}
