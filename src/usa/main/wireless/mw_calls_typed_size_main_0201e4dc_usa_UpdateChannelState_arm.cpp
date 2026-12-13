/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMpSession main_0201e4dc_usa_UpdateChannelState
#define QueueMpStates target_0201e300
#define UpdateMpBusyFlag target_0201ebe0
#define PollChannelReadyState target_0201efdc
#define MpAssertFailed target_0201856c
#define HasPendingMpError target_0201e4a8
#define ResetChannelEntry target_0201eb48
#define ClearChannelPendingFlags target_0201eab0
#define FinishMpStep target_0201ee1c
#define WirelessUpdate target_0201a108
#define RequestChannelTransition target_0201def8
#define RaiseMpError target_0201ef74
#define RunChannelHandlers target_0201ec24
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define GetChannelCurrentState target_0201e16c
#define MemCopyAsm target_020956d8
#define LatchChannelFlag target_0201f020
#define UpdateChannelStates target_0201f048
#define ResetMpStateMachine target_0201e908
#define ClearMpError target_0201dc84
#define RequestChannelClose_0201dd94 target_0201dd94
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void MpAssertFailed(int);
int HasPendingMpError(MpMgr *), GetChannelCurrentState(MpMgr *), QueueMpStates(MpMgr *, int);
void MemCopyAsm(void *, void *, unsigned);
void UpdateMpBusyFlag(MpMgr *), ResetChannelEntry(MpMgr *), ClearChannelPendingFlags(MpMgr *, int),
    LatchChannelFlag(MpMgr *), UpdateChannelStates(MpMgr *), FinishMpStep(MpMgr *),
    WirelessUpdate(MpSRMgr *), RequestChannelTransition(MpMgr *), RaiseMpError(MpMgr *, int),
    ResetMpStateMachine(MpMgr *), ClearMpError(MpMgr *, int), RequestChannelClose_0201dd94(MpMgr *),
    PollChannelReadyState(MpMgr *), RunChannelHandlers(MpMgr *);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

/* The session's per-frame update (nothing before the WM buffers exist):
 * 1. Finishes a reset after an error: on failure resets again, else the
 *    session is IDLE with an empty queue, and a pending child reconnect
 *    is queued (MP_STATE_CHILD_MP) instead of the reset.
 * 2. Latches field17C9, runs the step handlers' state updates and takes
 *    the result of the last step (FinishMpStep).
 * 3. While WM is up, runs the send/receive manager (WirelessUpdate); an
 *    MP_RECORD_2 from the parent ends a child session with
 *    MP_ERROR_ENDED_BY_PARENT, a full record queue raises
 *    MP_ERROR_WM_FAILED.
 * 4. When shutting down and no error is pending: aborts on a fatal error,
 *    clears another error once nothing is busy, or else ends parent and
 *    child mode and queues the steps to IDLE and NONE.
 * 5. Takes over a pending error one frame after it was raised (notifying
 *    through PollChannelReadyState in that frame); while an error is in
 *    effect nothing more is done.
 * 6. Ages the found parents, taking new scan results into free slots
 *    with a lifetime of parentLifetime + 60 frames, and runs the step
 *    handlers (RunChannelHandlers).
 * 7. In IDLE about to connect as a child, takes a requested reconnect. */
extern "C" void UpdateMpSession(MpMgr *session) {
  if (!session->wmBuffer)
    return;
  if (session->resetting) {
    InterruptGuard irq;
    if (!session->resetDone) {
      UpdateMpBusyFlag(session);
      return;
    }
    if (session->resetFailed) {
      ResetChannelEntry(session);
      ClearChannelPendingFlags(session, 1);
    } else {
      session->state = MP_STATE_IDLE;
      for (int i = 0; i < MP_STATE_QUEUE_SIZE; ++i)
        session->stateQueue[i] = MP_STATE_END;
      session->stepBusy = 0;
      session->stepDone = 0;
      session->stepFailed = 0;
      session->scanning = 0;
      if (!session->reconnecting) {
        ResetChannelEntry(session);
        ClearChannelPendingFlags(session, 1);
      }
      if (session->reconnecting) {
        session->reconnecting = 0;
        ++session->field1C92;
        QueueMpStates(session, MP_STATE_CHILD_MP);
      }
    }
    session->resetting = 0;
    session->resetDone = 0;
    session->resetFailed = 0;
  }
  LatchChannelFlag(session);
  UpdateChannelStates(session);
  FinishMpStep(session);
  if (GetChannelCurrentState(session)) {
    WirelessUpdate(session->srMgr);
    if (session->srMgr->field151A) {
      if (session->parentMode)
        MpAssertFailed(0x18a2);
      else {
        RequestChannelTransition(session);
        RaiseMpError(session, MP_ERROR_ENDED_BY_PARENT);
      }
    }
    if (session->srMgr->queueOverflow)
      RaiseMpError(session, MP_ERROR_WM_FAILED);
  }
  UpdateMpBusyFlag(session);
  u8 notify = 0;
  {
    InterruptGuard irq;
    if (session->shuttingDown) {
      if (!session->busy && !session->state)
        MpAssertFailed(0x18d8);
      if (!HasPendingMpError(session)) {
        if (session->error == MP_ERROR_FATAL) {
          ResetMpStateMachine(session);
          UpdateMpBusyFlag(session);
        } else if (!session->busy) {
          if (((volatile MpMgr *)session)->error)
            ClearMpError(session, 0);
          else {
            if (session->parentMode)
              RequestChannelClose_0201dd94(session);
            if (session->childMode)
              RequestChannelTransition(session);
            QueueMpStates(session, MP_STATE_IDLE);
            QueueMpStates(session, MP_STATE_NONE);
          }
        }
      }
    }
    if (HasPendingMpError(session)) {
      if (session->errorRaised) {
        session->errorRaised = 0;
        notify = 1;
      } else {
        session->error = session->pendingError;
        session->pendingError = MP_ERROR_NONE;
      }
    }
  }
  if (notify) {
    PollChannelReadyState(session);
    return;
  }
  {
    InterruptGuard irq;
    if (session->error)
      return;
  }
  {
    InterruptGuard irq;
    for (int i = 0; i < MP_MAX_FOUND_PARENTS; ++i) {
      MpFoundParent &parent = session->foundParents[i];
      MpFoundParent &result = session->scanResults[i];
      if (parent.timer && !--parent.timer)
        result.timer = 0;
      if (parent.timer && !result.timer)
        parent.timer = 0;
      else if (result.timer == 1) {
        result.timer = 2;
        MemCopyAsm(&result, &parent, MP_WM_BSS_DESC_SIZE);
        parent.timer = session->parentLifetime + 60;
      }
    }
  }
  RunChannelHandlers(session);
  if (session->state == MP_STATE_IDLE && session->stateQueue[0] == MP_STATE_CHILD_CONNECTED) {
    u8 reconnect;
    {
      InterruptGuard irq;
      reconnect = session->reconnectRequested;
      session->reconnectRequested = 0;
    }
    if (reconnect) {
      PollChannelReadyState(session);
      session->reconnecting = 1;
    }
  }
}
