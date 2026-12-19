/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteGlobalMpMgr main_0201d798_usa_m2c_consensus_sweep_sp2p4_this_all
#define gMpMgr target_021a2b34
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* The session's vtable: its destructor, plain and deleting. */
typedef struct MpMgrVtable {
    void *destruct;
    void (*destructAndFree)(MpMgr *session);
} MpMgrVtable;

/* Deletes the one wireless session, if there is one. */
void DeleteGlobalMpMgr(void)
{
    if (gMpMgr == 0) {
        return;
    }
    if (gMpMgr != 0) {
        (*(MpMgrVtable **)gMpMgr)->destructAndFree(gMpMgr);
    }
    gMpMgr = 0;
}
