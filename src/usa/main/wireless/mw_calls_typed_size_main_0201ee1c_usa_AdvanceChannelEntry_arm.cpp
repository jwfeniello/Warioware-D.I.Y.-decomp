/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishMpStep main_0201ee1c_usa_AdvanceChannelEntry
#define ResetChannelEntry target_0201eb48
#define ClearChannelPendingFlags target_0201eab0
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};
extern "C" void ResetChannelEntry(MpMgr *), ClearChannelPendingFlags(MpMgr *, int);

/* Takes the result of the state step in flight once its WM callback ran
 * (stepDone): unless it failed, the session enters the first queued
 * state and the queue moves up. On entering IDLE, ResetChannelEntry runs
 * if field23C2 is set, and ClearChannelPendingFlags(session, 0) runs.
 * The step flags are cleared either way. */
extern "C" void FinishMpStep(MpMgr *session) {
  InterruptGuard irq;
  if (!session->stepDone)
    return;
  if (!session->stepFailed) {
    session->state = session->stateQueue[0];
    for (int i = 0; i < MP_STATE_QUEUE_SIZE - 1; ++i)
      session->stateQueue[i] = session->stateQueue[i + 1];
    session->stateQueue[MP_STATE_QUEUE_SIZE - 1] = MP_STATE_END;
    if (session->state == MP_STATE_IDLE && session->field23C2)
      ResetChannelEntry(session);
    if (session->state == MP_STATE_IDLE)
      ClearChannelPendingFlags(session, 0);
  }
  session->stepBusy = 0;
  session->stepDone = 0;
  session->stepFailed = 0;
}
