/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Wireless_OnParentStartMp main_020207e4_usa_m2c
#define HandleParentEndMpResult main_02020890_usa_m2c
#define TransferAssertFailed main_02020b8c_usa_m2c
#define Wireless_OnEndParent main_02020790_usa_m2c
#define ResetMpRecvHandleVirtual main_02020a1c_usa_m2c
#define ResetMpSendHandleVirtual main_02020a48_usa_m2c
#define SetOperationRunning main_02020d3c_usa_m2c
#define HandleEndParentResult main_020207ac_usa_m2c
#define EndTransferOperation main_02020d9c_usa_m2c
#define ConstructTransferWorker main_02020e00_usa_m2c
#define Wireless_OnParentEndMp main_02020874_usa_m2c
#define gMpMgr target_021a2b34
#define InitTransferOperation target_02020c78
#define HandleParentStartMPEvent target_02020800
#define RaiseMpError target_0201ef74
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
#define ResetMpRecvHandle target_02018b8c
#define ResetMpSendHandle target_02018850
#define InitTransferConfig target_02020b98
#define ResetTransferConnectionState target_02022f34
#define ClearTransferEvents target_02023c3c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"
#include "wwdiy/transfer_calls.h"

#define CheckFailed target_02020b8c      /* TransferAssertFailed, below */

void target_020207ac(MpMgr *session, const MpWmResult *result); /* HandleEndParentResult, below */
void target_02020890(MpMgr *session, const MpWmResult *result); /* HandleParentEndMpResult, below */
void HandleParentStartMPEvent(MpMgr *session, const MpWmResult *result);

/* ---- Local wireless: WM callbacks of a parent's steps ---- */

/* WM callback: data exchange started on the parent. */
void Wireless_OnParentStartMp(const MpWmResult *result)
{
    HandleParentStartMPEvent(gMpMgr, result);
}

/* The data exchange of the parent has ended (PARENT_MP to PARENT). */
void HandleParentEndMpResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != 0) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* A failed check in the Wi-Fi worker: calls itself for ever, so the game
 * stops here. `line` is the line of the check in the original source. */
void TransferAssertFailed(int line)
{
    CheckFailed(line);
}

/* WM callback: the parent was ended. */
void Wireless_OnEndParent(const MpWmResult *result)
{
    target_020207ac(gMpMgr, result);
}

/* IMpRecvHandle's reset (vtable): no tag, not claimed. */
void ResetMpRecvHandleVirtual(MpRecvHandle *receiver)
{
    ResetMpRecvHandle(receiver);
}

/* IMpSendHandle's reset (vtable): no acknowledgements, timer at 0. */
void ResetMpSendHandleVirtual(MpSendHandle *sender)
{
    ResetMpSendHandle(sender);
}

/* ---- The Wi-Fi worker ---- */

/* An operation of the worker goes from started to running. */
void SetOperationRunning(TransferOperation *operation)
{
    if (operation->idle != 0) {
        CheckFailed(0x1C4);
    }
    if (operation->finishing != 0) {
        CheckFailed(0x1C5);
    }
    if (operation->started == 0) {
        CheckFailed(0x1C6);
    }
    operation->started = 0;
    operation->running = 1;
}

/* The parent was ended (PARENT to PARENT_READY). */
void HandleEndParentResult(MpMgr *session, const MpWmResult *result)
{
    if (result->errcode != 0) {
        RaiseMpError(session, MP_ERROR_WM_FAILED);
        FailMpStep(session, MP_ANY_STEP);
        return;
    }
    CompleteMpStep(session, MP_ANY_STEP);
}

/* An operation of the worker goes from finishing back to idle. */
void EndTransferOperation(TransferOperation *operation)
{
    if (operation->running != 0) {
        CheckFailed(0x1CD);
    }
    if (operation->started != 0) {
        CheckFailed(0x1CE);
    }
    if (operation->finishing == 0) {
        CheckFailed(0x1CF);
    }
    operation->finishing = 0;
    operation->idle = 1;
}

/* The constructor: no buffers, default settings, offline, no requests, and
 * a status that says idle. InitTransferWorker sets the worker up later. */
TransferWorker *ConstructTransferWorker(TransferWorker *worker)
{
    worker->initialized = 0;
    worker->manualUpdates = 0;
    worker->userDataDirty = 0;
    worker->userDataDirtyChanged = 0;
    worker->linkLevel = 0;
    InitTransferConfig(&worker->config);
    worker->userData = 0;
    worker->friends = 0;
    worker->friendOrder = 0;
    worker->friendFlags = 0;
    worker->friendData = 0;
    worker->friendCount = 0;
    worker->selfFriend = 0;
    worker->pendingFriend = 0;
    worker->scratchFriend = 0;
    worker->unknown9C = 0;
    worker->unknownA0 = 0;
    worker->selfIsToken = 0;
    worker->errorState = 0;
    worker->localError = 0;
    worker->errorClearable = 0;
    worker->errorNeedsShutdown = 0;
    worker->errorReported = 0;
    worker->errorDisconnects = 0;
    worker->dwcError = 0;
    worker->errorCode = 0;
    worker->errorType = 0;
    InitTransferOperation(&worker->operationA);
    InitTransferOperation(&worker->operationB);
    InitTransferOperation(&worker->operationC);
    worker->updatePending = 0;
    worker->threadIdle = 1;
    worker->stopThread = 0;

    /* the requests */
    worker->reqAdvance = 0;
    worker->reqStartSession = 0;
    worker->reqStartSessionArg = 0;
    worker->reqCancelError = 0;
    worker->reqAddFriend = 0;
    worker->reqAddFriendArg1 = 0;
    worker->reqAddFriendArg2 = 0;
    worker->reqAddFriendArg3 = 0;
    worker->reqSetFriend = 0;
    worker->reqSetFriendArg = 0;
    worker->reqRemoveFriend = 0;
    worker->reqRemoveFriendIndex = 0;
    worker->reqCompactFriends = 0;
    worker->reqEnableOperationB = 0;
    worker->reqOperationBEnabled = 0;
    worker->reqClearNdFailed = 0;
    worker->reqNdCancel = 0;
    worker->reqNdSetAttributes = 0;
    worker->reqOperationB1Args[0] = 0;
    worker->reqOperationB1Args[1] = 0;
    worker->reqOperationB1Args[2] = 0;
    worker->reqNdCount = 0;
    worker->reqNdList = 0;
    worker->reqOperationB3Args[0] = 0;
    worker->reqOperationB3Args[1] = 0;
    worker->reqOperationB3Args[2] = 0;
    worker->reqNdFile = 0;
    worker->reqOperationB4Args[0] = 0;
    worker->reqOperationB4Args[1] = 0;
    worker->reqOperationB4Args[2] = 0;
    worker->reqEnableOperationC = 0;
    worker->reqOperationCEnabled = 0;
    worker->reqClearStorageFailed = 0;
    worker->reqCommand = 0;
    worker->unknown31A0 = 0;
    worker->unknown31A1 = 0;
    worker->unknown31A2 = 0;

    /* the status */
    worker->statusLinkLevel = 0;
    worker->statusLevelBusy = 0;
    worker->statusSessionReady = 0;
    worker->statusIdle = 1;
    worker->statusHasError = 0;
    worker->statusErrorReported = 0;
    worker->statusErrorState = 0;
    worker->statusErrorCode = 0;
    worker->statusErrorDisconnects = 0;
    worker->statusErrorClass = 0;
    worker->statusUserData = 0;
    worker->statusHasProfile = 0;
    worker->statusProfileId = 0;
    worker->statusFriends = 0;
    worker->statusFriendOrder = 0;
    worker->statusFriendFlags = 0;
    worker->statusFriendData = 0;
    worker->statusFriendsChanged = 0;
    worker->statusFriendResult = 0;
    worker->statusOperationBRunning = 0;
    worker->statusOperationBReady = 1;
    worker->statusOperationBBusy = 0;
    worker->statusNdFailed = 0;
    worker->statusNdCount = 0;
    worker->statusNdReceived = 0;
    worker->statusNdSize = 0;
    worker->statusOperationCRunning = 0;
    worker->statusOperationCReady = 1;
    worker->statusStorageBusy = 0;
    worker->statusStorageFailed = 0;
    worker->statusUserDataDirty = 0;

    ResetTransferConnectionState(worker);
    ClearTransferEvents(worker);
    return worker;
}

/* WM callback: the data exchange of the parent has ended. */
void Wireless_OnParentEndMp(const MpWmResult *result)
{
    target_02020890(gMpMgr, result);
}
