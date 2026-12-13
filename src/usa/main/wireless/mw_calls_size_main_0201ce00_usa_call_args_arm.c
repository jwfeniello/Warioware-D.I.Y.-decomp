/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceMpRecvWindow main_0201ce00_usa_call_args
#define GetPendingByteCount target_02018be8
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"

int MpAssertFailed(int);
extern int GetPendingByteCount();

/* Handles the sender's MP_RECORD_10 for `window` of `receiver`: with all
 * bytes received the transfer is finished, otherwise the receiver moves
 * to the next window (asserting the current one is full). Answers for
 * another window, or before any byte arrived, are ignored. The repeated
 * tests are kept as matched. */
void AdvanceMpRecvWindow(MpSRMgr *manager, MpRecvHandle *receiver, unsigned window) {
    if (window != receiver->base.window) {
        return;
    }
    if ((receiver->base.progress != 0) && (GetPendingByteCount(receiver) == 0)) {
        if (receiver->base.progress == 0) {
            return;
        }
        if (GetPendingByteCount(receiver) == 0) {
            receiver->base.finished = 1;
        }
        return;
    }
    if (receiver->base.progress == 0) {
        return;
    }
    if (receiver->base.packetIndex != receiver->base.windowSize) {
        MpAssertFailed(0x10e1U);
    }
    receiver->base.window = receiver->base.window + 1;
    receiver->base.packetIndex = 0;
}
