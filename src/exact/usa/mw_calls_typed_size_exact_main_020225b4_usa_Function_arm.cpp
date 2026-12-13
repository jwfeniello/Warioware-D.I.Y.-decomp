/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExchangeTransferRequests main_020225b4_usa_Function
#define AdvanceNetworkStateMachine target_02022d3c
#define RequestSessionStart target_02022db8
#define ClearTransferError target_02023970
#define AddFriend target_02024bf8
#define SetFriendAt target_02024db4
#define ResetWorkerEntry target_02024eac
#define CompactFriendList target_02024efc
#define SetFlagFC1Guarded target_02025108
#define IsWorkerResultReady target_02025184
#define CheckConnectionOrSetError target_020251ac
#define BeginWorkerUpdate target_020251f4
#define StartNdFileListRequest target_02025244
#define StartNdFileRequest target_020252b0
#define SetFlagFEAGuarded target_02025838
#define StartNetworkRequestIfReadyB target_02025878
#define StartNetworkRequestIfReadyC target_020258d0
#define StartNetworkRequest target_02025928
#define CallCheckNetworkRequestReady target_02025974
#define StartNetworkRequestIfReady target_02025980
#define StartNetworkRequestWithCallback target_020259e0
#define StartNamedNetworkTransfer target_02025a54
#define OpenNamedNetworkTransferIfReady target_02025ac0
#define StartNetworkRequestIfReady_02025b18 target_02025b18
#define StartNetworkTransfer target_02025bb8
#define StartNetworkRequest7Args target_02025c24
#define StartNetworkRequest6Args target_02025c9c
#define IsAtTargetLevel target_02022e04
#define IsTransferIdleState target_02022f04
#define GetReportedErrorState target_0202364c
#define GetReportedErrorCode target_02023664
#define ClassifyConnectionError target_02023684
#define MemCopyAsm target_020956d8
#define ResetConnectionEntryState target_02024770
#define CompareSaveRecordEntries target_02024fd8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"

extern "C" {
void AdvanceNetworkStateMachine(...);
void RequestSessionStart(...);
void ClearTransferError(...);
u32 AddFriend(...);
u32 SetFriendAt(...);
void ResetWorkerEntry(...);
void CompactFriendList(...);
void SetFlagFC1Guarded(...);
void IsWorkerResultReady(...);
void CheckConnectionOrSetError(...);
void BeginWorkerUpdate(...);
void StartNdFileListRequest(...);
void StartNdFileRequest(...);
void SetFlagFEAGuarded(...);
void StartNetworkRequestIfReadyB(...);
void StartNetworkRequestIfReadyC(...);
void StartNetworkRequest(...);
void CallCheckNetworkRequestReady(...);
void StartNetworkRequestIfReady(...);
void StartNetworkRequestWithCallback(...);
void StartNamedNetworkTransfer(...);
void OpenNamedNetworkTransferIfReady(...);
void StartNetworkRequestIfReady_02025b18(...);
void StartNetworkTransfer(...);
void StartNetworkRequest7Args(...);
void StartNetworkRequest6Args(...);
u8 IsAtTargetLevel(...);
u8 IsTransferIdleState(...);
u32 GetReportedErrorState(...);
u32 GetReportedErrorCode(...);
u32 ClassifyConnectionError(...);
void MemCopyAsm(...);
u32 ResetConnectionEntryState(...);
u32 target_02245634(...);
void CompareSaveRecordEntries(...);
void target_02216c7c(...);
}

/* Exchanges requests and status between the game and the worker; it runs
 * on the game's side: RequestWorkerUpdate calls it while no update is
 * pending, so the worker thread is asleep. While the session is not ready the friend, operation and
 * command requests are dropped.
 * Each request flag set by the game runs its routine with the stored
 * arguments and is cleared; the operation B requests run only while
 * operation B is running and the numbered command (1-12) only while
 * operation C is running. A friend request that finishes (result other
 * than 1, still working) sets statusFriendsChanged and statusFriendResult.
 * Then it publishes the status snapshot: link level, readiness, error
 * state, the copied user data, the operation flags, and the notice byte
 * (the worker's when it changed, otherwise it takes the game's back). */
extern "C" void ExchangeTransferRequests(TransferWorker *worker) {
    u32 result;
    if (worker->statusSessionReady == 0) {
        worker->reqAddFriend = 0;
        worker->reqSetFriend = 0;
        worker->reqRemoveFriend = 0;
        worker->reqCompactFriends = 0;
        worker->reqEnableOperationB = 0;
        worker->reqClearFC7 = 0;
        worker->reqOperationB0 = 0;
        worker->reqOperationB1 = 0;
        worker->reqOperationB2 = 0;
        worker->reqOperationB3 = 0;
        worker->reqOperationB4 = 0;
        worker->reqEnableOperationC = 0;
        worker->reqClearFF4 = 0;
        worker->reqCommand = 0;
    }
    worker->updatesSeen = worker->updateRequests;
    if (worker->reqAdvance) {
        AdvanceNetworkStateMachine(worker);
        worker->reqAdvance = 0;
    }
    if (worker->reqStartSession) {
        RequestSessionStart(worker, worker->reqStartSessionArg);
        worker->reqStartSession = 0;
    }
    if (worker->reqCancelError) {
        ClearTransferError(worker);
        worker->reqCancelError = 0;
    }
    if (worker->reqAddFriend) {
        result = AddFriend(worker, &worker->reqAddFriendRecord, worker->reqAddFriendArg1, worker->reqAddFriendArg2, worker->reqAddFriendArg3);
        if (result != 1) {
            worker->reqAddFriend = 0;
            worker->statusFriendsChanged = 1;
            worker->statusFriendResult = result;
        }
    }
    if (worker->reqSetFriend) {
        result = SetFriendAt(worker, &worker->reqSetFriendRecord, worker->reqSetFriendArg);
        if (result != 1) {
            worker->reqSetFriend = 0;
            worker->statusFriendsChanged = 1;
            worker->statusFriendResult = result;
        }
    }
    if (worker->reqRemoveFriend) {
        ResetWorkerEntry(worker, worker->reqRemoveFriendIndex);
        worker->reqRemoveFriend = 0;
        worker->statusFriendsChanged = 1;
    }
    if (worker->reqCompactFriends) {
        CompactFriendList(worker);
        worker->reqCompactFriends = 0;
        worker->statusFriendsChanged = 1;
    }
    if (worker->reqEnableOperationB) {
        worker->reqEnableOperationB = 0;
        SetFlagFC1Guarded(worker, worker->reqOperationBEnabled);
    }
    if (worker->reqClearFC7) {
        worker->reqClearFC7 = 0;
        worker->unknownFC7 = 0;
    }
    if (worker->operationB.running) {
        if (worker->reqOperationB0) {
            worker->reqOperationB0 = 0;
            IsWorkerResultReady(worker);
        }
        if (worker->reqOperationB1) {
            worker->reqOperationB1 = 0;
            CheckConnectionOrSetError(worker, worker->reqOperationB1Args[0], worker->reqOperationB1Args[1], worker->reqOperationB1Args[2]);
        }
        if (worker->reqOperationB2) {
            worker->reqOperationB2 = 0;
            BeginWorkerUpdate(worker);
        }
        if (worker->reqOperationB3) {
            worker->reqOperationB3 = 0;
            StartNdFileListRequest(worker, worker->reqOperationB3Args[0], worker->reqOperationB3Args[1], worker->reqOperationB3Args[2]);
        }
        if (worker->reqOperationB4) {
            worker->reqOperationB4 = 0;
            StartNdFileRequest(worker, worker->reqOperationB4Args[0], worker->reqOperationB4Args[1], worker->reqOperationB4Args[2]);
        }
    } else {
        worker->reqOperationB0 = 0;
        worker->reqOperationB1 = 0;
        worker->reqOperationB2 = 0;
        worker->reqOperationB3 = 0;
        worker->reqOperationB4 = 0;
    }
    if (worker->reqEnableOperationC) {
        worker->reqEnableOperationC = 0;
        SetFlagFEAGuarded(worker, worker->reqOperationCEnabled);
    }
    if (worker->reqClearFF4) {
        worker->reqClearFF4 = 0;
        worker->unknownFF4 = 0;
    }
    if (worker->operationC.running) {
        switch (worker->reqCommand) {
        case 1:
            StartNetworkRequestIfReadyB(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 2:
            StartNetworkRequestIfReadyC(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 3:
            StartNetworkRequest(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1]);
            break;
        case 4:
            CallCheckNetworkRequestReady(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2]);
            break;
        case 5:
            StartNetworkRequestIfReady(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4]);
            break;
        case 6:
            StartNetworkRequestWithCallback(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 7:
            StartNamedNetworkTransfer(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4], worker->reqCommandArgs[5]);
            break;
        case 8:
            OpenNamedNetworkTransferIfReady(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 9:
            StartNetworkRequestIfReady_02025b18(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4]);
            break;
        case 10:
            StartNetworkTransfer(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2]);
            break;
        case 11:
            StartNetworkRequest7Args(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4], worker->reqCommandArgs[5], worker->reqCommandArgs[6]);
            break;
        case 12:
            StartNetworkRequest6Args(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4], worker->reqCommandArgs[5]);
            break;
        }
        worker->reqCommand = 0;
    } else {
        worker->reqCommand = 0;
    }
    worker->statusLinkLevel = worker->linkLevel;
    worker->statusLevelBusy = worker->levelBusy;
    worker->statusSessionReady = IsAtTargetLevel(worker);
    worker->statusIdle = IsTransferIdleState(worker);
    worker->statusHasError = worker->errorState != 0;
    worker->statusErrorReported = (worker->errorReported != 0 && worker->errorState != 0);
    worker->statusErrorState = GetReportedErrorState(worker);
    worker->statusErrorCode = GetReportedErrorCode(worker);
    worker->statusErrorDisconnects = worker->errorDisconnects;
    worker->statusErrorClass = ClassifyConnectionError(worker);
    if (worker->userData != 0 && worker->statusUserData != 0) {
        MemCopyAsm(worker->userData, worker->statusUserData, sizeof(TransferUserData));
    }
    worker->statusFlag4 = (ResetConnectionEntryState(worker) & 4) != 0;
    worker->status31C8 = target_02245634(worker->userData, worker->selfFriend);
    CompareSaveRecordEntries(worker);
    worker->statusOperationBRunning = worker->operationB.running;
    worker->statusOperationBReady = (worker->operationB.idle != 0 && worker->operationB.enabled == 0);
    worker->statusOperationBBusy = (worker->unknownFDD != 0 || worker->operationBPending != 0);
    worker->statusFC7 = worker->unknownFC7;
    worker->statusFCC = worker->unknownFCC;
    if (worker->statusOperationBRunning) {
        target_02216c7c(&worker->status31EC, &worker->status31F0);
    }
    worker->statusOperationCRunning = worker->operationC.running;
    worker->statusOperationCReady = (worker->operationC.idle != 0 && worker->operationC.enabled == 0);
    worker->statusFF0Set = worker->unknownFF0 != 0;
    worker->statusFF4 = worker->unknownFF4;
    if (worker->noticeChanged) {
        worker->statusNotice = worker->notice;
        worker->noticeChanged = 0;
    } else {
        worker->notice = worker->statusNotice;
    }
}
