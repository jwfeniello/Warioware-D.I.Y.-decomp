#include "wwdiy/multiplayer_calls.h"

/* A step routine, as a member function pointer of the session. */
typedef int (MpMgr::*MpStepRoutine)();

/* What the session does in a state with no step to take. */
struct MpIdleHandler {
    int state;
    MpStepRoutine handler;
};
#define gMpIdleHandlers target_020b76a8
#define MP_IDLE_HANDLERS 3

extern "C" MpIdleHandler gMpIdleHandlers[];
extern "C" void LookupMpStepHandler(MpStepRoutine *, int from, int to);
extern "C" void FinishMpStep(MpMgr *), UpdateMpBusyFlag(MpMgr *);
extern "C" int IsMpStepPending(MpMgr *);

/* Runs the steps of the state queue while no WM call is under way. A step
 * that needs no callback ends at once and the next one follows; a failed
 * one stops the run. With the queue empty it runs the handler of the state
 * (scanning: the next scan; parent: new game info), if it has one. */
extern "C" void RunMpSteps(MpMgr *session) {
    while (!session->stepBusy) {
        int waiting = 0, failed = 0;
        while (!waiting && session->stateQueue[0] != MP_STATE_END) {
            MpStepRoutine routine;
            MpStepRoutine found;
            LookupMpStepHandler(&found, session->state, *(volatile int *)&session->stateQueue[0]);
            routine = found;
            if (!routine)
                MpAssertFailed(0x1ae2);
            if (routine) {
                session->stepBusy = 1;
                int result = (session->*routine)();
                waiting = (result == MP_STEP_WAITING);
                failed = (result == MP_STEP_FAILED);
                if (!waiting) {
                    if (failed)
                        FailMpStep(session, MP_ANY_STEP);
                    else
                        CompleteMpStep(session, MP_ANY_STEP);
                    FinishMpStep(session);
                }
            }
            if (failed)
                break;
        }
        if (failed || waiting || IsMpStepPending(session))
            break;
        for (unsigned long i = 0; i < MP_IDLE_HANDLERS; i++) {
            if (session->state == gMpIdleHandlers[i].state) {
                (session->*((MpIdleHandler *)((char *)gMpIdleHandlers + 12 * i))->handler)();
                break;
            }
        }
        if (!IsMpStepPending(session))
            break;
    }
    UpdateMpBusyFlag(session);
}
