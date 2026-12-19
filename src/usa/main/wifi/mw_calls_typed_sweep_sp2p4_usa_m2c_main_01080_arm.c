/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetUserDataFlags main_02024770_usa_m2c_sweep_sp2p4_flags_var_r4_2
#define GetFriendRecordFlags main_020249b4_usa_m2c_sweep_sp2p4_flags_var_r4
#define StartNdCountRequest main_020251f4_usa_m2c_sweep_sp2p4_byte
#define TransferAssertFailed target_02020b8c
#define CanStartNdRequest target_02025148
#define BeginNdCall target_02025620
#define FailNdCall target_02025678
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* The ov030 routines; the DWC names are probable. */
#define IsUserDataValid target_02245464      /* DWC_CheckUserData */
#define HasUserProfile target_022454a8       /* DWC_CheckHasProfile */
#define IsUserDataOfThisSystem target_022454d8 /* DWC_CheckValidConsole */
#define IsUserDataChanged target_02245598    /* DWC_CheckDirtyFlag */
#define IsFriendRecordUsed target_02245434   /* DWC_IsValidFriendData */
#define IsFriendMutual target_02244e10       /* DWC_IsBuddyFriendData */
#define GetFriendRecordType target_02244edc  /* DWC_GetFriendDataType */
#define CountNdFiles target_02216bbc         /* DWC_NdGetFileListNumAsync */

/* The state of the player's Wi-Fi user data, as TRANSFER_USER_ bits. Data
 * without a profile counts as belonging to this DS system. */
int GetUserDataFlags(TransferWorker *worker)
{
    int flags;
    int valid;

    if (worker->initialized == 0) {
        TransferAssertFailed(0x1720);
    }
    if (worker->userData == 0) {
        TransferAssertFailed(0x1721);
    }
    valid = 0;
    if (IsUserDataValid(worker->userData) != 0) {
        valid |= TRANSFER_USER_VALID;
    }
    if (HasUserProfile(worker->userData) != 0) {
        flags = valid | TRANSFER_USER_HAS_PROFILE;
        if (IsUserDataOfThisSystem(worker->userData) != 0) {
            flags |= TRANSFER_USER_OWN_SYSTEM;
        }
    } else {
        flags = valid | TRANSFER_USER_OWN_SYSTEM;
    }
    if (IsUserDataChanged(worker->userData) == 0) {
        flags |= TRANSFER_USER_UNCHANGED;
    }
    return flags;
}

/* The state of a friend record, as TRANSFER_FRIEND_ bits; 0 for none. */
int GetFriendRecordFlags(const TransferFriend *record)
{
    int flags = 0;

    if (record == 0) {
        return 0;
    }
    if (IsFriendRecordUsed(record) != 0) {
        flags |= TRANSFER_FRIEND_USED;
    }
    if (IsFriendMutual(record) != 0) {
        flags |= TRANSFER_FRIEND_MUTUAL;
    }
    switch (GetFriendRecordType(record)) {
    case 0:
        break;
    default:
        break;
    /* each type has the bits of the ones below it as well */
    case 3:
        flags |= TRANSFER_FRIEND_IS_PROFILE;
    case 2:
        flags |= TRANSFER_FRIEND_IS_KEY;
    case 1:
        flags |= TRANSFER_FRIEND_IS_TOKEN;
        break;
    }
    return flags;
}

/* Operation B request 2: asks the download library how many files there
 * are; the number arrives in ndValue and becomes ndCount. */
void StartNdCountRequest(TransferWorker *worker)
{
    if (CanStartNdRequest(worker) == 0) {
        worker->ndFailed = 1;
        return;
    }
    worker->ndValue = 0;
    worker->ndCount = 0;
    worker->ndListReady = 0;
    BeginNdCall(worker);
    if (CountNdFiles(&worker->ndValue) != 0) {
        return;
    }
    FailNdCall(worker);
}
