/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRejectRecord main_0201cf74_usa_flowtables
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;

/* Handles an MP_RECORD_REJECT from `aid`: the registered receiver with
 * that AID and tag gets the AID in its doneMask, which makes
 * ProcessChannelOwnerClose close it. */
void HandleRejectRecord(MpSRMgr *manager, u8 aid, int tag) {
    unsigned i;
    MpRecvHandle *receiver;

    for (i = 0; i < MP_MAX_HANDLES; i += 1) {
    receiver = manager->receivers[i];
    if ((receiver != 0) && (aid == receiver->aid) && (tag == receiver->tag)) {
        receiver->base.doneMask = receiver->base.doneMask | (1 << aid);
        return;
    }
    }
    return;
}
