/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PublishFriendList main_02024fd8_usa_m2c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* Copies the worker's friend list (records, order, flags, game data) to the
 * status block the game reads, and its "user data must be saved" flag when
 * the worker changed it. */
void PublishFriendList(TransferWorker *worker)
{
    if (worker->friends != 0 && worker->statusFriends != 0) {
        MI_CpuCopy8(worker->friends, worker->statusFriends,
                   worker->friendCount * sizeof(TransferFriend));
    }
    if (worker->friendOrder != 0 && worker->statusFriendOrder != 0) {
        MI_CpuCopy8(worker->friendOrder, worker->statusFriendOrder, worker->friendCount * 4);
    }
    if (worker->friendFlags != 0 && worker->statusFriendFlags != 0) {
        MI_CpuCopy8(worker->friendFlags, worker->statusFriendFlags, worker->friendCount);
    }
    if (worker->friendData != 0 && worker->statusFriendData != 0) {
        MI_CpuCopy8(worker->friendData, worker->statusFriendData,
                   worker->friendCount * worker->config.friendDataSize);
    }
    if (worker->userDataDirtyChanged != 0) {
        worker->statusUserDataDirty = worker->userDataDirty;
        worker->userDataDirtyChanged = 0;
    }
}
