/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMpSRMgr main_0201d8cc_usa_SetChannelBuffer_v0
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
void MpAssertFailed(int);
}

// Empty scope object; it reserves the frame slot seen in retail.
struct ScopeTag { ScopeTag() {} ~ScopeTag() {} };

/* Selects the send/receive manager the session uses: `manager`, or the
 * session's own one when it is 0. Only allowed before the WM buffers are
 * allocated (assertion). */
extern "C" void SetMpSRMgr(MpMgr *session, MpSRMgr *manager)
{
    ScopeTag scope;
    unsigned prior = OS_DisableInterrupts();
    if (session->wmBuffer)
        MpAssertFailed(0x14a4);
    if (!manager)
        manager = &session->sr;
    session->srMgr = manager;
    OS_RestoreInterrupts(prior);

}
