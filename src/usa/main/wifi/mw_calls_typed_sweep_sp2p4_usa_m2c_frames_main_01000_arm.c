/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddFriendByCodeNow main_020220cc_usa_m2c_sweep_sp2p4_frame_18
#define TransferAssertFailed target_02020b8c
#define MakeFriendFromKey target_02024a88
#define AddFriend target_02024bf8
#define PublishFriendList target_02024fd8
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* Registers the friend with a friend code the player typed (two words): in
 * entry `index`, or the first free one if negative. With `probe` set it
 * only checks the code. Returns an enum TransferFriendResult. */
int AddFriendByCodeNow(TransferWorker *worker, unsigned keyLow, unsigned keyHigh,
                          int *outIndex, int index, unsigned char probe)
{
    struct {                                 /* one struct, for the order on the stack */
        unsigned key[2];
        TransferFriend record;
    } frame;
    int result;

    if (worker->manualUpdates == 0) {
        TransferAssertFailed(0x877);
    }
    frame.key[0] = keyLow;
    frame.key[1] = keyHigh;
    if (MakeFriendFromKey(worker, &frame.record, frame.key) == 0) {
        result = TRANSFER_FRIEND_INVALID;
    } else {
        result = AddFriend(worker, &frame.record, outIndex, index, probe);
    }
    PublishFriendList(worker);
    return result;
}
