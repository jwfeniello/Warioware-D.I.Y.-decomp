#include "wwdiy/multiplayer_calls.h"

/* The send/receive manager of the session; there must be one. */
MpSRMgr *GetMpSRMgr(MpMgr *session)
{
    if (session->srMgr == 0) {
        MpAssertFailed(0x14AA);
    }
    return session->srMgr;
}
