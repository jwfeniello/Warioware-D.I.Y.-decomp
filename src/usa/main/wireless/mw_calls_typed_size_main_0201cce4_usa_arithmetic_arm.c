/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMpReceivers main_0201cce4_usa_arithmetic
#define QueueChannelEventRecord target_0201bd80
#define ConsumePendingFlag target_02018c2c
#define CloseChannelSlotsForOwner target_02019e10
/* NAMES END */
#include "wwdiy/multiplayer.h"

void CloseChannelSlotsForOwner(MpSRMgr *manager, MpRecvHandle *receiver);
void QueueChannelEventRecord(MpSRMgr *manager, MpRecvHandle *receiver);
int ConsumePendingFlag(MpRecvHandle *receiver);

/* Once a frame for the receivers: each one that skipped a packet asks its
 * sender for a resend (an MP_RECORD_8). A registered receiver whose own
 * AID is in its doneMask (its sender dropped it with an MP_RECORD_REJECT)
 * is closed instead. */
void UpdateMpReceivers(MpSRMgr *manager) {
    int aid;
    int slot;
    MpRecvHandle *receiver;

    aid = 0;
    do {
        if (ConsumePendingFlag(&manager->recordReceivers[aid].recv) != 0) {
            QueueChannelEventRecord(manager, &manager->recordReceivers[aid].recv);
        }
        aid += 1;
    } while (aid < MP_MAX_PEERS);
    slot = 0;
    do {
        receiver = manager->receivers[slot];
        if (receiver != 0) {
            if (receiver->base.doneMask & (1 << receiver->aid)) {
                CloseChannelSlotsForOwner(manager, receiver);
            } else if (ConsumePendingFlag(receiver) != 0) {
                QueueChannelEventRecord(manager, receiver);
            }
        }
        slot += 1;
    } while (slot < MP_MAX_HANDLES);
}
