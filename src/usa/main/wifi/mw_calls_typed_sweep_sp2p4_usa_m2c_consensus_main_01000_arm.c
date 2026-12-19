/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenConnectDialogue main_020219cc_usa_m2c_consensus_sweep_sp2p4_natural
#define PushTransferEvent target_02023d6c
#define GetUserDataFlags target_02024770
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* The player wants to connect to Nintendo WFC: opens the dialogue, if the
 * worker is offline and no event waits. The first question depends on the
 * user data: never online before, saved on another DS system, or fine. */
void OpenConnectDialogue(TransferWorker *worker)
{
    if (worker->statusIdle == 0) {
        return;
    }
    if (worker->eventKind[0] != TRANSFER_EVENT_NONE) {
        return;
    }
    if (worker->linkState != TRANSFER_LINK_IDLE) {
        TransferAssertFailed(0x61A);
    }
    worker->linkState = TRANSFER_LINK_IDLE;
    if (!(GetUserDataFlags(worker) & TRANSFER_USER_HAS_PROFILE)) {
        worker->linkState = TRANSFER_LINK_ASK_FIRST;
        PushTransferEvent(worker, TRANSFER_EVENT_NOTICE, TRANSFER_NOTICE_ASK_FIRST);
        return;
    }
    if (!(GetUserDataFlags(worker) & TRANSFER_USER_OWN_SYSTEM)) {
        worker->linkState = TRANSFER_LINK_OTHER_SYSTEM;
        PushTransferEvent(worker, TRANSFER_EVENT_NOTICE, TRANSFER_NOTICE_OTHER_SYSTEM);
        return;
    }
    worker->linkState = TRANSFER_LINK_ASK_CONNECT;
    PushTransferEvent(worker, TRANSFER_EVENT_NOTICE, TRANSFER_NOTICE_ASK_CONNECT);
}
