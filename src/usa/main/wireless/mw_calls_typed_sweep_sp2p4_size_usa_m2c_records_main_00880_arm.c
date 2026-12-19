/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndMpModes main_0201eab0_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* The session is idle again: if its end was asked for (field23C5 for a
 * parent, field23C6 for a child; `force` ends both), it is no longer a
 * parent or a child. */
void EndMpModes(MpMgr *session, int force)
{
    if (force != 0) {
        session->field23C5 = 1;
        session->field23C6 = 1;
    }
    if (session->field23C5 != 0 && session->parentMode != 0) {
        session->parentMode = 0;
    }
    session->field23C5 = 0;
    if (session->field23C6 != 0 && session->childMode != 0) {
        session->childMode = 0;
    }
    session->field23C6 = 0;
}
