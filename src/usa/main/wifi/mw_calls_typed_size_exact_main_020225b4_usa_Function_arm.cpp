/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExchangeTransferRequests main_020225b4_usa_Function
#define GoOnline target_02022d3c
#define RequestDisconnect target_02022db8
#define ClearTransferError target_02023970
#define AddFriend target_02024bf8
#define SetFriendAt target_02024db4
#define DeleteFriendAt target_02024eac
#define CompactFriendList target_02024efc
#define EnableNd target_02025108
#define CancelNdCall target_02025184
#define SetNdAttributes target_020251ac
#define StartNdCountRequest target_020251f4
#define StartNdFileListRequest target_02025244
#define StartNdFileRequest target_020252b0
#define EnableStorage target_02025838
#define StartCreateRecord target_02025878
#define StartUpdateRecord target_020258d0
#define StartDeleteRecord target_02025928
#define StartStorageCheck target_02025974
#define StartMyRecords target_02025980
#define StartMyRecordIds target_020259e0
#define StartUploadToRecord target_02025a54
#define StartUpload target_02025ac0
#define StartDownloadOfRecord target_02025b18
#define StartDownload target_02025bb8
#define StartGetRecords target_02025c24
#define StartSearchRecords target_02025c9c
#define IsAtTargetLevel target_02022e04
#define IsTransferIdleState target_02022f04
#define GetReportedErrorState target_0202364c
#define GetReportedErrorCode target_02023664
#define ClassifyConnectionError target_02023684
#define MI_CpuCopy8 target_020956d8
#define GetUserDataFlags target_02024770
#define DWC_GetGsProfileId target_02245634
#define PublishFriendList target_02024fd8
#define DWC_NdGetProgress target_02216c7c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"

extern "C" {
void GoOnline(...);
void RequestDisconnect(...);
void ClearTransferError(...);
u32 AddFriend(...);
u32 SetFriendAt(...);
void DeleteFriendAt(...);
void CompactFriendList(...);
void EnableNd(...);
void CancelNdCall(...);
void SetNdAttributes(...);
void StartNdCountRequest(...);
void StartNdFileListRequest(...);
void StartNdFileRequest(...);
void EnableStorage(...);
void StartCreateRecord(...);
void StartUpdateRecord(...);
void StartDeleteRecord(...);
void StartStorageCheck(...);
void StartMyRecords(...);
void StartMyRecordIds(...);
void StartUploadToRecord(...);
void StartUpload(...);
void StartDownloadOfRecord(...);
void StartDownload(...);
void StartGetRecords(...);
void StartSearchRecords(...);
u8 IsAtTargetLevel(...);
u8 IsTransferIdleState(...);
u32 GetReportedErrorState(...);
u32 GetReportedErrorCode(...);
u32 ClassifyConnectionError(...);
void MI_CpuCopy8(...);
u32 GetUserDataFlags(...);
u32 DWC_GetGsProfileId(...);
void PublishFriendList(...);
void DWC_NdGetProgress(...);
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
        GoOnline(worker);
        worker->reqAdvance = 0;
    }
    if (worker->reqStartSession) {
        RequestDisconnect(worker, worker->reqStartSessionArg);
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
        DeleteFriendAt(worker, worker->reqRemoveFriendIndex);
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
        EnableNd(worker, worker->reqOperationBEnabled);
    }
    if (worker->reqClearFC7) {
        worker->reqClearFC7 = 0;
        worker->unknownFC7 = 0;
    }
    if (worker->operationB.running) {
        if (worker->reqOperationB0) {
            worker->reqOperationB0 = 0;
            CancelNdCall(worker);
        }
        if (worker->reqOperationB1) {
            worker->reqOperationB1 = 0;
            SetNdAttributes(worker, worker->reqOperationB1Args[0], worker->reqOperationB1Args[1], worker->reqOperationB1Args[2]);
        }
        if (worker->reqOperationB2) {
            worker->reqOperationB2 = 0;
            StartNdCountRequest(worker);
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
        EnableStorage(worker, worker->reqOperationCEnabled);
    }
    if (worker->reqClearFF4) {
        worker->reqClearFF4 = 0;
        worker->unknownFF4 = 0;
    }
    if (worker->operationC.running) {
        switch (worker->reqCommand) {
        case 1:
            StartCreateRecord(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 2:
            StartUpdateRecord(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 3:
            StartDeleteRecord(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1]);
            break;
        case 4:
            StartStorageCheck(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2]);
            break;
        case 5:
            StartMyRecords(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4]);
            break;
        case 6:
            StartMyRecordIds(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 7:
            StartUploadToRecord(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4], worker->reqCommandArgs[5]);
            break;
        case 8:
            StartUpload(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3]);
            break;
        case 9:
            StartDownloadOfRecord(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4]);
            break;
        case 10:
            StartDownload(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2]);
            break;
        case 11:
            StartGetRecords(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4], worker->reqCommandArgs[5], worker->reqCommandArgs[6]);
            break;
        case 12:
            StartSearchRecords(worker, worker->reqCommandArgs[0], worker->reqCommandArgs[1], worker->reqCommandArgs[2], worker->reqCommandArgs[3], worker->reqCommandArgs[4], worker->reqCommandArgs[5]);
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
        MI_CpuCopy8(worker->userData, worker->statusUserData, sizeof(TransferUserData));
    }
    worker->statusFlag4 = (GetUserDataFlags(worker) & 4) != 0;
    worker->status31C8 = DWC_GetGsProfileId(worker->userData, worker->selfFriend);
    PublishFriendList(worker);
    worker->statusOperationBRunning = worker->operationB.running;
    worker->statusOperationBReady = (worker->operationB.idle != 0 && worker->operationB.enabled == 0);
    worker->statusOperationBBusy = (worker->unknownFDD != 0 || worker->operationBPending != 0);
    worker->statusFC7 = worker->unknownFC7;
    worker->statusFCC = worker->unknownFCC;
    if (worker->statusOperationBRunning) {
        DWC_NdGetProgress(&worker->status31EC, &worker->status31F0);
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
