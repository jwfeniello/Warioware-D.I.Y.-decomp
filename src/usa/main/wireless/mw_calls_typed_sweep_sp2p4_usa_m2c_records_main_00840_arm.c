/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMpSession main_0201dba4_usa_m2c_records_sweep_sp2p4_natural
#define StopMpSession main_0201dbf8_usa_m2c_records_sweep_sp2p4_natural
#define MpAssertFailed target_0201856c
#define QueueMpStates target_0201e300
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Starts the session, which must be off: WM starts and goes to
 * MP_STATE_IDLE, ready to be a parent or a child. */
void StartMpSession(MpMgr *session)
{
    if (session->busy == 0 && session->state == MP_STATE_NONE) {
        /* it is off */
    } else {
        MpAssertFailed(0x1556);
    }
    if (session->busy == 0 && session->state == MP_STATE_NONE) {
        QueueMpStates(session, MP_STATE_IDLE);
    }
}

/* Asks the session to end; UpdateMpSession then takes it back to
 * MP_STATE_NONE. Does nothing if it is off. */
void StopMpSession(MpMgr *session)
{
    if (session->busy == 0 && session->state == MP_STATE_NONE) {
        return;
    }
    if (session->shuttingDown == 0) {
        session->shuttingDown = 1;
    }
}
