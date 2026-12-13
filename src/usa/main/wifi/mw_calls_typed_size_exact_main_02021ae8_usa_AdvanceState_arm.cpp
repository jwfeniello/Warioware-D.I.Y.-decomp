/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnswerTransferEvent main_02021ae8_usa_AdvanceState
#define PushTransferEvent target_02023d6c
#define TransferAssertFailed target_02020b8c
#define PopTransferEvent target_02023d04
#define MI_CpuFill8 target_0209561c
#define UpdateLocalEntryState target_02024728
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
#include "wwdiy/transfer_worker.h"
extern "C" void TransferAssertFailed(int);
extern "C" void PushTransferEvent(TransferWorker *, int, int);
extern "C" void PopTransferEvent(TransferWorker *, int);
extern "C" void MI_CpuFill8(void *, int, u32);
extern "C" void UpdateLocalEntryState(TransferWorker *);

/* Steps the worker's link state machine (TransferWorker.linkState, 0-10)
 * with the answer `answer` (0-3) to the event at the head of the event
 * queue, probably the game's reply to a prompt. Most states push the next
 * event for the game (PushTransferEvent(kind, code)) and move on;
 * states 5 and 8 wait for the session to be ready / the worker to be idle
 * and return 0 without consuming the event while they cannot proceed. An
 * answer a state does not expect is a fatal stop (TransferAssertFailed does
 * not return). Otherwise the head event is dropped; on a reset (states
 * 1, 2 and 4 with answer 1) event (1, 8) follows, and for states 1 and 4
 * the notice is raised and events (2, 0) and (1, 4) are queued; state 4
 * also clears the user data. Returns 1 when the event was consumed. */
extern "C" int AnswerTransferEvent(TransferWorker *worker, int answer)
{
    int abort = 0, reset = 0, clear = 0, fromState1 = 0;
    switch (worker->linkState) {
    case 0:
        break;
    case 1:
        if (answer == 1) { worker->linkState = 5; reset = 1; fromState1 = 1; }
        else worker->linkState = 0;
        break;
    case 2:
        if (answer == 1) { worker->linkState = 5; reset = 1; }
        else worker->linkState = 0;
        break;
    case 3:
        if (answer == 0) PushTransferEvent(worker, 1, 6);
        else if (answer == 1) { PushTransferEvent(worker, 3, 0); worker->linkState = 4; }
        else if (answer == 2) worker->linkState = 0;
        else TransferAssertFailed(0x6c3);
        break;
    case 4:
        if (answer == 0) PushTransferEvent(worker, 1, 7);
        else if (answer == 1) { worker->linkState = 5; reset = 1; clear = 1; }
        else if (answer == 2) { PushTransferEvent(worker, 1, 5); worker->linkState = 3; }
        else TransferAssertFailed(0x6de);
        break;
    case 5:
        if (worker->statusSessionReady != 0) worker->linkState = 6;
        else abort = 1;
        break;
    case 6:
        break;
    case 7:
        if (answer == 1) {
            PushTransferEvent(worker, 1, 0xb);
            worker->linkState = 8;
            if (worker->statusIdle == 0) { worker->reqAdvance = 0; worker->reqStartSession = 1; }
        } else if (answer == 2) worker->linkState = 6;
        else TransferAssertFailed(0x70f);
        break;
    case 8:
        if (worker->statusIdle == 0) abort = 1;
        else { PushTransferEvent(worker, 1, 0xc); worker->linkState = 9; }
        break;
    case 9:
        if (answer == 0) { PushTransferEvent(worker, 2, 0); worker->linkState = 10; }
        else TransferAssertFailed(0x72a);
        break;
    case 10:
        if (answer == 3) worker->linkState = 0;
        else TransferAssertFailed(0x737);
        break;
    default:
        TransferAssertFailed(0x742);
        break;
    }
    if (abort) return 0;
    PopTransferEvent(worker, answer);
    if (reset) {
        PushTransferEvent(worker, 1, 8);
        if (clear || fromState1) {
            worker->notice = 1;
            worker->noticeChanged = 1;
            PushTransferEvent(worker, 2, 0);
            PushTransferEvent(worker, 1, 4);
            if (clear) {
                MI_CpuFill8(worker->userData, 0, sizeof(TransferUserData));
                UpdateLocalEntryState(worker);
            }
            worker->unknownF6E = 1;
        }
        worker->reqAdvance = 1;
        worker->reqStartSession = 0;
    }
    return 1;
}
