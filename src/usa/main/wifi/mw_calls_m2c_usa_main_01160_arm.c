/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_SetFriendByCode main_020266b4_usa_m2c
#define Transfer_IsFriendRegistered main_02026624_usa_m2c
#define Transfer_SetFriendAt main_020266c4_usa_m2c
#define Transfer_GetFriendCode main_02026614_usa_m2c
#define Transfer_FindFriendIndex main_02026664_usa_m2c
#define Transfer_DeleteFriend main_020266d4_usa_m2c
#define Transfer_HasEvent main_02026544_usa_m2c
#define Transfer_IsStorageRequestPending main_020267e0_usa_m2c
#define Transfer_CopyFriendRecords main_02026604_usa_m2c
#define Transfer_GetHeadEventGroup main_02026574_usa_m2c
#define Transfer_IsFriendMutual main_02026634_usa_m2c
#define Transfer_GetFriendProfileId main_02026654_usa_m2c
#define Transfer_SetNdAttributes main_02026738_usa_m2c
#define Transfer_DismissError main_02026534_usa_m2c
#define Transfer_RequestOperationBEnabled main_020266e4_usa_m2c
#define Transfer_CopyOwnExchangeToken main_020265b0_usa_m2c
#define Transfer_CopyUserData main_02026594_usa_m2c
#define Transfer_IsFriendRecordValid main_02026644_usa_m2c
#define Transfer_IsNdRequestPending main_02026704_usa_m2c
#define Transfer_RequestOperationCEnabled main_020267d0_usa_m2c
#define Transfer_AnswerEvent main_02026584_usa_m2c
#define IsFriendRecordValid target_02021f9c
#define DismissTransferError target_02021ac4
#define CopyWifiUserData target_02021dd0
#define CopyOwnExchangeToken target_02021df4
#define CopyFriendRecords target_02021e3c
#define GetFriendCode target_02021ea0
#define IsFriendRegistered target_02021eec
#define IsFriendMutual target_02021f44
#define GetFriendProfileId target_02021ff4
#define FindFriendIndex target_02022044
#define SetFriendByCodeNow target_020221b8
#define SetFriendAtNow target_0202220c
#define DeleteFriendNow target_02022258
#define RequestOperationBEnabled target_02022294
#define RequestOperationCEnabled target_02022360
#define IsNdRequestPending target_020222e8
#define IsStorageRequestPending target_020223b4
#define RequestDownloadAttributes target_02026748
#define GetHeadEventGroup target_02023c64
#define AnswerTransferEvent target_02021ae8
/* NAMES END */
#include "wwdiy/transfer_calls.h"

void DismissTransferError(TransferWorker *worker);
void CopyWifiUserData(TransferWorker *worker, TransferUserData *userData);
int CopyOwnExchangeToken(TransferWorker *worker, TransferFriend *record);
void CopyFriendRecords(TransferWorker *worker, TransferFriend *records, unsigned count);
unsigned long long GetFriendCode(TransferWorker *worker, unsigned index);
int IsFriendRegistered(TransferWorker *worker, unsigned index);
int IsFriendMutual(TransferWorker *worker, unsigned index);
int IsFriendRecordValid(TransferWorker *worker, unsigned index);
int GetFriendProfileId(TransferWorker *worker, unsigned index);
int FindFriendIndex(TransferWorker *worker, const TransferFriend *record);
int SetFriendByCodeNow(TransferWorker *worker, unsigned keyLow, unsigned keyHigh, int index);
int SetFriendAtNow(TransferWorker *worker, const TransferFriend *record, int index);
void DeleteFriendNow(TransferWorker *worker, unsigned index);
int RequestOperationBEnabled(TransferWorker *worker, int enable);
int RequestOperationCEnabled(TransferWorker *worker, int enable);
int IsNdRequestPending(TransferWorker *worker);
int IsStorageRequestPending(TransferWorker *worker);
void RequestDownloadAttributes(TransferWorker *worker, int attribute1, int attribute2, int attribute3);

/* The game's calls: each takes the holder of the worker and passes the
 * worker itself to the routine that does the work. */

/* Replaces friend `index` by the one with this friend code (enum
 * TransferFriendResult). */
int Transfer_SetFriendByCode(TransferWorker **holder, unsigned keyLow, unsigned keyHigh,
                               int index)
{
    return SetFriendByCodeNow(*holder, keyLow, keyHigh, index);
}

/* Whether a friend is registered in entry `index`. */
int Transfer_IsFriendRegistered(TransferWorker **holder, unsigned index)
{
    return IsFriendRegistered(*holder, index);
}

/* Puts a friend record into entry `index` (enum TransferFriendResult). */
int Transfer_SetFriendAt(TransferWorker **holder, const TransferFriend *record,
                                       int index)
{
    return SetFriendAtNow(*holder, record, index);
}

/* The friend code of friend `index`, 0 if there is none yet. */
unsigned long long Transfer_GetFriendCode(TransferWorker **holder, unsigned index)
{
    return GetFriendCode(*holder, index);
}

/* The entry a friend is registered in, -1 for none. */
int Transfer_FindFriendIndex(TransferWorker **holder, const TransferFriend *record)
{
    return FindFriendIndex(*holder, record);
}

/* Deletes friend `index`. */
void Transfer_DeleteFriend(TransferWorker **holder, unsigned index)
{
    DeleteFriendNow(*holder, index);
}

/* Whether the dialogue has an event to show or answer. */
int Transfer_HasEvent(TransferWorker **holder)
{
    if ((*holder)->eventKind[0] != TRANSFER_EVENT_NONE) {
        return 1;
    }
    return 0;
}

/* Whether a storage request is under way. */
int Transfer_IsStorageRequestPending(TransferWorker **holder)
{
    return IsStorageRequestPending(*holder);
}

/* Copies the first `count` friend records, to be saved. */
void Transfer_CopyFriendRecords(TransferWorker **holder, TransferFriend *records, unsigned count)
{
    CopyFriendRecords(*holder, records, count);
}

/* How to show the event at the head of the dialogue (enum
 * TransferEventGroup). */
int Transfer_GetHeadEventGroup(TransferWorker **holder)
{
    return GetHeadEventGroup(*holder);
}

/* Whether friend `index` has registered this player too. */
int Transfer_IsFriendMutual(TransferWorker **holder, unsigned index)
{
    return IsFriendMutual(*holder, index);
}

/* The profile id of friend `index`, the owner of their storage records. */
int Transfer_GetFriendProfileId(TransferWorker **holder, unsigned index)
{
    return GetFriendProfileId(*holder, index);
}

/* Selects the files of the download library by their three attributes. */
void Transfer_SetNdAttributes(TransferWorker **holder, int attribute1, int attribute2,
                                int attribute3)
{
    RequestDownloadAttributes(*holder, attribute1, attribute2, attribute3);
}

/* The player has seen the error message. */
void Transfer_DismissError(TransferWorker **holder)
{
    DismissTransferError(*holder);
}

/* Switches the download library on or off; 1 once that is done. */
int Transfer_RequestOperationBEnabled(TransferWorker **holder, int enable)
{
    return RequestOperationBEnabled(*holder, enable);
}

/* Copies the player's own exchange token, if it has no friend code yet. */
int Transfer_CopyOwnExchangeToken(TransferWorker **holder, TransferFriend *record)
{
    return CopyOwnExchangeToken(*holder, record);
}

/* Copies the player's Wi-Fi user data, to be saved. */
void Transfer_CopyUserData(TransferWorker **holder, TransferUserData *userData)
{
    CopyWifiUserData(*holder, userData);
}

/* Whether entry `index` holds a complete friend (see IsFriendRecordValid). */
int Transfer_IsFriendRecordValid(TransferWorker **holder, unsigned index)
{
    return IsFriendRecordValid(*holder, index);
}

/* Whether the download library is busy. */
int Transfer_IsNdRequestPending(TransferWorker **holder)
{
    return IsNdRequestPending(*holder);
}

/* Switches the online storage on or off; 1 once that is done. */
int Transfer_RequestOperationCEnabled(TransferWorker **holder, int enable)
{
    return RequestOperationCEnabled(*holder, enable);
}

/* Gives the player's answer (enum TransferAnswer) to the dialogue. */
int Transfer_AnswerEvent(TransferWorker **holder, int answer)
{
    return AnswerTransferEvent(*holder, answer);
}
