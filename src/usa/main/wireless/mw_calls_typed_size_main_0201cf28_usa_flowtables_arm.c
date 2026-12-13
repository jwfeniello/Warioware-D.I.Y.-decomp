/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleClaimRecord main_0201cf28_usa_flowtables
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;

/* Handles an MP_RECORD_CLAIM from `aid`: the registered receiver with
 * that AID and tag is marked as claimed by a sender. */
void HandleClaimRecord(MpSRMgr *manager, u8 aid, int tag) {
    unsigned i;
    MpRecvHandle *receiver;

    for (i = 0; i < MP_MAX_HANDLES; i += 1) {
    receiver = manager->receivers[i];
    if ((receiver != 0) && (aid == receiver->aid) && (tag == receiver->tag)) {
        receiver->claimed = 1;
        break;
    }
    }
    return;
}
