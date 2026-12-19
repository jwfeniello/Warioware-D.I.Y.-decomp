/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetFriendCode main_02021ea0_usa_m2c_records_sweep_sp2p4_natural
#define IsFriendRegistered main_02021eec_usa_m2c_records_sweep_sp2p4_natural
#define IsFriendMutual main_02021f44_usa_m2c_records_sweep_sp2p4_natural
#define GetFriendProfileId main_02021ff4_usa_m2c_records_sweep_sp2p4_natural
#define TransferAssertFailed target_02020b8c
#define GetFriendRecordFlags target_020249b4
/* NAMES END */
#include "wwdiy/transfer_calls.h"

#define ReadFriendKey target_0224560c        /* probably DWC_GetFriendKey */
#define GetProfileId target_02245634         /* probably DWC_GetGsProfileId */

/* These four read friend `index` in the status block, the copy of the
 * friend list for the game. */

/* The friend code, 0 if the record holds none (yet). */
unsigned long long GetFriendCode(TransferWorker *worker, unsigned index)
{
    if (worker->statusFriends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x7DC);
    }
    return ReadFriendKey(&worker->statusFriends[index]);
}

/* Whether a friend is registered in the entry. */
int IsFriendRegistered(TransferWorker *worker, unsigned index)
{
    if (worker->statusFriends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x7F1);
    }
    if (GetFriendRecordFlags(&worker->statusFriends[index]) & TRANSFER_FRIEND_USED) {
        return 1;
    }
    return 0;
}

/* Whether the friend has registered this player too. */
int IsFriendMutual(TransferWorker *worker, unsigned index)
{
    if (worker->statusFriends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x7F8);
    }
    if (GetFriendRecordFlags(&worker->statusFriends[index]) & TRANSFER_FRIEND_MUTUAL) {
        return 1;
    }
    return 0;
}

/* The friend's profile id, the owner of their storage records. */
int GetFriendProfileId(TransferWorker *worker, unsigned index)
{
    if (worker->statusFriends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x806);
    }
    return GetProfileId(worker->statusUserData, &worker->statusFriends[index]);
}
