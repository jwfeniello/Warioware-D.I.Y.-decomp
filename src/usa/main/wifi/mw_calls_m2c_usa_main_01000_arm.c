/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsStorageRequestPending main_020223b4_usa_m2c
#define CopyWifiUserData main_02021dd0_usa_m2c
#define SetFriendByCodeNow main_020221b8_usa_m2c
#define DeleteFriendNow main_02022258_usa_m2c
#define GoOnline main_02022d3c_usa_m2c
#define SetFriendAtNow main_0202220c_usa_m2c
#define AddFriendNow main_02022154_usa_m2c
#define CopyOwnExchangeToken main_02021df4_usa_m2c
#define RequestDisconnect main_02022db8_usa_m2c
#define ShutDownTransferWorker main_02022cec_usa_m2c
#define IsFriendRecordUsed main_02021e24_usa_m2c
#define IsNdRequestPending main_020222e8_usa_m2c
#define TransferAssertFailed target_02020b8c
#define PublishFriendList target_02024fd8
#define MI_CpuCopy8 target_020956d8
#define QueueOfflineLevel target_02022ec4
#define IsTransferIdleState target_02022f04
#define SetFriendFromKey target_02024d68
#define DeleteFriendAt target_02024eac
#define QueueInternetLevel target_02022e68
#define QueueStateTransition target_02023130
#define SetFriendAt target_02024db4
#define AddFriend target_02024bf8
#define IsAtTargetLevel target_02022e04
#define StopNdAndStorage target_02025094
#define GetFriendRecordFlags target_020249b4
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* Whether a request to the online storage waits or is under way. */
unsigned char IsStorageRequestPending(TransferWorker *worker)
{
    if (worker->reqEnableOperationC != 0) {
        return 1;
    }
    if (worker->reqClearStorageFailed != 0) {
        return 1;
    }
    if (worker->reqCommand != TRANSFER_COMMAND_NONE) {
        return 1;
    }
    return worker->statusStorageBusy;
}

/* Copies the player's Wi-Fi user data, to be saved. */
void CopyWifiUserData(TransferWorker *worker, TransferUserData *userData)
{
    if (worker->statusUserData != 0 && userData != 0) {
        MI_CpuCopy8(worker->statusUserData, userData, sizeof(TransferUserData));
    }
}

/* ---- Changing the friend list ----
 * Called by the game, so only while no thread does the updates. Each
 * changes the worker's list and then copies it to the status block. */

/* Replaces friend `index` by the one with this friend code: an enum
 * TransferFriendResult. */
int SetFriendByCodeNow(TransferWorker *worker, unsigned keyLow, unsigned keyHigh, int index)
{
    int result;

    if (worker->manualUpdates == 0) {
        TransferAssertFailed(0x8A7);
    }
    result = SetFriendFromKey(worker, keyLow, keyHigh, index);
    PublishFriendList(worker);
    return result;
}

/* Deletes friend `index`. */
void DeleteFriendNow(TransferWorker *worker, unsigned index)
{
    if (worker->manualUpdates == 0) {
        TransferAssertFailed(0x8C5);
    }
    DeleteFriendAt(worker, index);
    PublishFriendList(worker);
}

/* Goes online: queues the move to the level the worker's mode aims for, the
 * internet or the login. */
void GoOnline(TransferWorker *worker)
{
    if (worker->manualUpdates != 0) {
        TransferAssertFailed(0xC1C);
    }
    switch (worker->config.mode) {
    case TRANSFER_MODE_INTERNET:
        QueueInternetLevel(worker);
        return;
    case TRANSFER_MODE_LOGIN:
        if (worker->initialized == 0) {
            TransferAssertFailed(0xC89);
        }
        QueueStateTransition(worker, TRANSFER_LEVEL_LOGGED_IN);
        return;
    default:
        TransferAssertFailed(0xC24);
        return;
    }
}

/* Puts a friend record into entry `index` (see SetFriendByCodeNow). */
int SetFriendAtNow(TransferWorker *worker, const TransferFriend *record, int index)
{
    int result;

    if (worker->manualUpdates == 0) {
        TransferAssertFailed(0x8AF);
    }
    result = SetFriendAt(worker, record, index);
    PublishFriendList(worker);
    return result;
}

/* Adds a friend record to the list (see SetFriendByCodeNow): in entry
 * `index`, or the first free one if negative; `outIndex` gets the entry.
 * With `probe` set it only checks whether that is possible. */
int AddFriendNow(TransferWorker *worker, const TransferFriend *record,
                                int *outIndex, int index, unsigned char probe)
{
    int result;

    if (worker->manualUpdates == 0) {
        TransferAssertFailed(0x87F);
    }
    result = AddFriend(worker, record, outIndex, index, probe);
    PublishFriendList(worker);
    return result;
}

/* ---- */

/* Copies the player's own friend record while it is still an exchange
 * token (before the first connection gives a friend code). Returns whether
 * there was one. */
int CopyOwnExchangeToken(TransferWorker *worker, TransferFriend *record)
{
    if (worker->selfIsToken != 0) {
        if (worker->scratchFriend != 0 && record != 0) {
            MI_CpuCopy8(worker->scratchFriend, record, sizeof(TransferFriend));
            return 1;
        }
    }
    return 0;
}

/* Goes offline from the target level when the player disconnects; `arg` is
 * kept with the request (its use is not known). */
void RequestDisconnect(TransferWorker *worker, unsigned char arg)
{
    if (worker->manualUpdates != 0) {
        TransferAssertFailed(0xC2C);
    }
    if (IsAtTargetLevel(worker) == 0) {
        return;
    }
    worker->sessionRequested = 1;
    worker->sessionArg = arg;
    QueueOfflineLevel(worker);
}

/* Takes the worker offline before it is released. Returns whether it is
 * offline and both the download library and the storage are stopped; until
 * then the caller asks again. */
int ShutDownTransferWorker(TransferWorker *worker)
{
    int released;

    if (IsTransferIdleState(worker) == 0) {
        worker->shutdownRequested = 1;
        QueueOfflineLevel(worker);
    }
    released = 1;
    if (IsTransferIdleState(worker) == 0) {
        released = 0;
    }
    if (StopNdAndStorage(worker) == 0) {
        released = 0;
    }
    return released;
}

/* Whether a friend record is in use (holds a token, a key or a friend). */
int IsFriendRecordUsed(const TransferFriend *record)
{
    if (GetFriendRecordFlags(record) & TRANSFER_FRIEND_USED) {
        return 1;
    }
    return 0;
}

/* Whether a request to the download library waits or is under way. */
unsigned char IsNdRequestPending(TransferWorker *worker)
{
    if (worker->reqEnableOperationB != 0) {
        return 1;
    }
    if (worker->reqClearNdFailed != 0) {
        return 1;
    }
    if (worker->reqNdCancel != 0) {
        return 1;
    }
    if (worker->reqNdSetAttributes != 0) {
        return 1;
    }
    if (worker->reqNdCount != 0) {
        return 1;
    }
    if (worker->reqNdList != 0) {
        return 1;
    }
    if (worker->reqNdFile != 0) {
        return 1;
    }
    return worker->statusOperationBBusy;
}
