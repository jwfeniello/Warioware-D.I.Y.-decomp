/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpSRMgr main_0201d91c_usa_m2c_stackargs_sweep_sp2p4_natural_o1p
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* The send/receive manager of the session; there must be one. */
MpSRMgr *GetMpSRMgr(MpMgr *session)
{
    if (session->srMgr == 0) {
        MpAssertFailed(0x14AA);
    }
    return session->srMgr;
}
