#include "wwdiy/multiplayer_calls.h"

/* Whether the session is completely off. */
int IsMpSessionOff(MpMgr *session)
{
    if (session->busy == 0 && session->state == MP_STATE_NONE) {
        return 1;
    }
    return 0;
}

/* Whether an error has stopped the session. */
int HasMpError(MpMgr *session)
{
    if (session->error != MP_ERROR_NONE) {
        return 1;
    }
    return 0;
}

/* One update of the session, each frame. */
void RunMpSession(MpMgr *session)
{
    UpdateMpSession(session);
}

/* Whether the session has its WM buffers (AllocMpWmBuffers), which it needs
 * before it can start. */
int AreMpBuffersAllocated(MpMgr *session)
{
    if (session->wmBuffer != 0) {
        return 1;
    }
    return 0;
}

/* Child: whether slot `index` holds a parent that can be shown and
 * chosen. */
int IsMpParentFound(MpMgr *session, unsigned index)
{
    if (index >= MP_MAX_FOUND_PARENTS) {
        MpAssertFailed(0x16AD);
    }
    if (session->foundParents[index].timer > MP_PARENT_FADING_FRAMES) {
        return 1;
    }
    return 0;
}
