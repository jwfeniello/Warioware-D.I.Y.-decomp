/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMpSession main_0201e4dc_usa_UpdateChannelState
#define QueueMpStates target_0201e300
#define UpdateMpBusyFlag target_0201ebe0
#define ResetMpHardware target_0201efdc
#define MpAssertFailed target_0201856c
#define HasPendingMpError target_0201e4a8
#define ResetMpToIdle target_0201eb48
#define EndMpModes target_0201eab0
#define FinishMpStep target_0201ee1c
#define WirelessUpdate target_0201a108
#define EndMpChildSession target_0201def8
#define RaiseMpError target_0201ef74
#define RunMpSteps target_0201ec24
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define IsMpConnected target_0201e16c
#define MI_CpuCopy8 target_020956d8
#define LatchChannelFlag target_0201f020
#define UpdateMpConnections target_0201f048
#define ResetMpStateMachine target_0201e908
#define ClearMpError target_0201dc84
#define EndMpParentSession target_0201dd94
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
void MpAssertFailed(int);
int HasPendingMpError(MpMgr *), IsMpConnected(MpMgr *), QueueMpStates(MpMgr *, int);
void MI_CpuCopy8(void *, void *, unsigned);
void UpdateMpBusyFlag(MpMgr *), ResetMpToIdle(MpMgr *), EndMpModes(MpMgr *, int),
    LatchChannelFlag(MpMgr *), UpdateMpConnections(MpMgr *), FinishMpStep(MpMgr *),
    WirelessUpdate(MpSRMgr *), EndMpChildSession(MpMgr *), RaiseMpError(MpMgr *, int),
    ResetMpStateMachine(MpMgr *), ClearMpError(MpMgr *, int), EndMpParentSession(MpMgr *),
    ResetMpHardware(MpMgr *), RunMpSteps(MpMgr *);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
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
 *    through ResetMpHardware in that frame); while an error is in
 *    effect nothing more is done.
 * 6. Ages the found parents, taking new scan results into free slots
 *    with a lifetime of parentLifetime + 60 frames, and runs the step
 *    handlers (RunMpSteps).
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
      ResetMpToIdle(session);
      EndMpModes(session, 1);
    } else {
      session->state = MP_STATE_IDLE;
      for (int i = 0; i < MP_STATE_QUEUE_SIZE; ++i)
        session->stateQueue[i] = MP_STATE_END;
      session->stepBusy = 0;
      session->stepDone = 0;
      session->stepFailed = 0;
      session->scanning = 0;
      if (!session->reconnecting) {
        ResetMpToIdle(session);
        EndMpModes(session, 1);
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
  UpdateMpConnections(session);
  FinishMpStep(session);
  if (IsMpConnected(session)) {
    WirelessUpdate(session->srMgr);
    if (session->srMgr->field151A) {
      if (session->parentMode)
        MpAssertFailed(0x18a2);
      else {
        EndMpChildSession(session);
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
              EndMpParentSession(session);
            if (session->childMode)
              EndMpChildSession(session);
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
    ResetMpHardware(session);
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
        MI_CpuCopy8(&result, &parent, MP_WM_BSS_DESC_SIZE);
        parent.timer = session->parentLifetime + 60;
      }
    }
  }
  RunMpSteps(session);
  if (session->state == MP_STATE_IDLE && session->stateQueue[0] == MP_STATE_CHILD_CONNECTED) {
    u8 reconnect;
    {
      InterruptGuard irq;
      reconnect = session->reconnectRequested;
      session->reconnectRequested = 0;
    }
    if (reconnect) {
      ResetMpHardware(session);
      session->reconnecting = 1;
    }
  }
}
