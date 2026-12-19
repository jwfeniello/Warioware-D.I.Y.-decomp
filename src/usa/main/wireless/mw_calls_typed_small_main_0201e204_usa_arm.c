/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMpConnections main_0201e204_usa_call
#define ResetMpParentParam main_0201e9c0_usa_body
#define ResetMpConnections main_0201eb10_usa_call
#define ResetMpToIdle main_0201eb48_usa_call
#define ResetMpHardware main_0201efdc_usa_call
#define MpStepFinishWm main_0201f540_usa_call
#define MpStepEnable main_0201f574_usa_call
#define MpStepDisable main_0201f5a8_usa_call
#define MpStepPowerOn main_0201f5dc_usa_call
#define MpStepPowerOff main_0201f610_usa_call
#define MpStepEndScan main_0201f80c_usa_call
#define MpStepDisconnect main_0201f948_usa_call
#define MpStepEndChildMp main_0201fa38_usa_call
#define MpStepDropChannel main_0201fa6c_usa
#define MpStepSetParentParameter main_0201fa74_usa_call
#define MpStepDropParentParameter main_0201fab0_usa_call
#define MpStepStartParent main_0201fab8_usa_call
#define MpStepEndParent main_0201faec_usa_call
#define MpStepEndParentMp main_0201fba0_usa_call
#define HandleResetResult main_0201fbf0_usa_call
#define RaiseMpError target_0201ef74
#define IsMpAidConnected target_0201f214
#define ClearMpConnections target_0201e980
#define ResetChannelSlots target_0201a040
#define WM_EndMP target_0209fa44
#define ResetMpChildState target_0201ea30
#define WM_Reset target_0209f018
#define WM_Finish target_0209dff0
#define WM_Enable target_0209ee5c
#define Wireless_OnEnable target_0201ff84
#define WM_Disable target_0209eed0
#define Wireless_OnDisable target_0201ffd8
#define WM_PowerOn target_0209ef10
#define Wireless_OnPowerOn target_0202002c
#define WM_PowerOff target_0209ef50
#define Wireless_OnPowerOff target_020200b0
#define WM_EndScan target_0209f4a4
#define Wireless_OnEndScan target_020202e0
#define WM_Disconnect target_0209f5b0
#define Wireless_OnDisconnect target_020205f4
#define Wireless_OnChildEndMp target_020205a0
#define WM_SetParentParameter target_0209f090
#define Wireless_OnSetParentParameter target_02020648
#define WM_StartParent target_0209f218
#define Wireless_OnStartParent target_0202069c
#define WM_EndParent target_0209f228
#define Wireless_OnEndParent target_02020790
#define Wireless_OnParentEndMp target_02020874
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

int IsMpAidConnected(MpMgr *session, unsigned aid);

/* The number of connected systems, this DS included. */
int CountMpConnections(MpMgr *session)
{
  int count = 0;
  unsigned int aid;

  for (aid = 0; aid < MP_MAX_PEERS; ++aid) {
    if (IsMpAidConnected(session, aid) != 0)
      ++count;
  }
  return count;
}

/* Parent: clears WM's parent parameters and what belongs to them: no new
 * children, new game info to send, no channel measured. */
void ResetMpParentParam(MpMgr *session)
{
  MpParentParam *param = (MpParentParam *)session->parentParam;

  param->userGameInfo = 0;
  param->userGameInfoLength = 0;
  param->ggid = 0;
  param->tgid = 0;
  param->entryFlag = 0;
  param->maxEntry = 0;
  param->multiBootFlag = 0;
  param->keySharing = 0;
  param->beaconPeriod = 0;
  param->channel = 0;
  param->parentMaxSize = 0;
  param->childMaxSize = 0;
  session->acceptingChildren = session->field1A60;
  session->entryChanged = 0;
  session->gameInfoChanged = 1;
  session->gameInfoSetBusy = 0;
  session->gameInfoSetDone = 0;
  session->gameInfoSetRetry = 0;
  session->bestBusyRatio = 0;
  session->bestChannels = 0;
  session->nextChannel = 0;
}

/* Forgets every connection before a new one is made; on reaching
 * MP_STATE_IDLE again the rest is reset too (ResetMpToIdle). */
void ResetMpConnections(MpMgr *session)
{
  session->field17C8 = MP_AID_UNKNOWN;
  session->field17C9 = MP_AID_UNKNOWN;
  ClearMpConnections(session);
  ResetChannelSlots(session->srMgr);
  session->field23C2 = 1;
}

/* Forgets every connection, the parent parameters and the reconnecting and
 * found parents: the session is idle again. */
void ResetMpToIdle(MpMgr *session)
{
  session->field17C8 = MP_AID_UNKNOWN;
  session->field17C9 = MP_AID_UNKNOWN;
  ClearMpConnections(session);
  target_0201e9c0(session);                         /* ResetMpParentParam, above */
  ResetMpChildState(session);
  ResetChannelSlots(session->srMgr);
  session->field23C2 = 0;
}

/* After an error: resets the wireless hardware, once
 * (Wireless_OnReset hears of the end). */
void ResetMpHardware(MpMgr *session)
{
  if (session->resetting == 0) {
    if (WM_Reset(target_0201fbd4) == MP_WM_OPERATING)
      session->resetting = 1;
    else
      RaiseMpError(session, MP_ERROR_FATAL);
  }
}

/* ---- The steps of a session ----
 * Each makes one WM call; see wwdiy/multiplayer_calls.h. */

/* INITIALIZED to NONE: WM ends, at once. */
int MpStepFinishWm(MpMgr *session)
{
  if (WM_Finish() != 0) {
    RaiseMpError(session, MP_ERROR_FATAL);
    return MP_STEP_FAILED;
  } else {
    session->shuttingDown = 0;
    return MP_STEP_DONE;
  }
}

/* INITIALIZED to ENABLED. */
int MpStepEnable(MpMgr *session)
{
  if (WM_Enable(Wireless_OnEnable) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_FATAL);
  return MP_STEP_FAILED;
}

/* ENABLED to INITIALIZED. */
int MpStepDisable(MpMgr *session)
{
  if (WM_Disable(Wireless_OnDisable) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_FATAL);
  return MP_STEP_FAILED;
}

/* ENABLED to IDLE: the wireless hardware goes on. */
int MpStepPowerOn(MpMgr *session)
{
  if (WM_PowerOn(Wireless_OnPowerOn) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_FATAL);
  return MP_STEP_FAILED;
}

/* IDLE to ENABLED: it goes off. */
int MpStepPowerOff(MpMgr *session)
{
  if (WM_PowerOff(Wireless_OnPowerOff) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_FATAL);
  return MP_STEP_FAILED;
}

/* SCANNING to IDLE: the search for parents ends. */
int MpStepEndScan(MpMgr *session)
{
  if (WM_EndScan(Wireless_OnEndScan) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* CHILD_CONNECTED to IDLE: leaves the parent. */
int MpStepDisconnect(MpMgr *session)
{
  if (WM_Disconnect(Wireless_OnDisconnect, MP_PARENT_AID) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* CHILD_MP to CHILD_CONNECTED: the child stops exchanging data. */
int MpStepEndChildMp(MpMgr *session)
{
  if (WM_EndMP(Wireless_OnChildEndMp) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* CHANNEL_CHOSEN to IDLE: nothing to undo. */
int MpStepDropChannel(void)
{
  return MP_STEP_DONE;
}

/* CHANNEL_CHOSEN to PARENT_READY: gives WM the parent parameters. */
int MpStepSetParentParameter(MpMgr *session)
{
  if (WM_SetParentParameter(Wireless_OnSetParentParameter, session->parentParam) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* PARENT_READY to CHANNEL_CHOSEN: nothing to undo. */
int MpStepDropParentParameter(void)
{
  return MP_STEP_DONE;
}

/* PARENT_READY to PARENT: the beacon starts, children may connect. */
int MpStepStartParent(MpMgr *session)
{
  if (WM_StartParent(Wireless_OnStartParent) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* PARENT to PARENT_READY: the parent ends. */
int MpStepEndParent(MpMgr *session)
{
  if (WM_EndParent(Wireless_OnEndParent) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* PARENT_MP to PARENT: the parent stops exchanging data. */
int MpStepEndParentMp(MpMgr *session)
{
  if (WM_EndMP(Wireless_OnParentEndMp) == MP_WM_OPERATING)
    return MP_STEP_WAITING;
  RaiseMpError(session, MP_ERROR_WM_FAILED);
  return MP_STEP_FAILED;
}

/* The reset of the wireless hardware has ended (ResetMpHardware). */
void HandleResetResult(MpMgr *session, const MpWmResult *result)
{
  int errcode = result->errcode;

  session->resetDone = 1;
  if (errcode != 0) {
    RaiseMpError(session, MP_ERROR_FATAL);
    session->resetFailed = 1;
  }
}
