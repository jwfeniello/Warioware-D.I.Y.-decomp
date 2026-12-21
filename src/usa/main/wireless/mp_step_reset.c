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
