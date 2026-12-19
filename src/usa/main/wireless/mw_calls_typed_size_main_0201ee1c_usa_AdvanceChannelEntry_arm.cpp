/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishMpStep main_0201ee1c_usa_AdvanceChannelEntry
#define ResetMpToIdle target_0201eb48
#define EndMpModes target_0201eab0
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
};
extern "C" void ResetMpToIdle(MpMgr *), EndMpModes(MpMgr *, int);

/* Takes the result of the state step in flight once its WM callback ran
 * (stepDone): unless it failed, the session enters the first queued
 * state and the queue moves up. On entering IDLE, ResetMpToIdle runs
 * if field23C2 is set, and EndMpModes(session, 0) runs.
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
      ResetMpToIdle(session);
    if (session->state == MP_STATE_IDLE)
      EndMpModes(session, 0);
  }
  session->stepBusy = 0;
  session->stepDone = 0;
  session->stepFailed = 0;
}
