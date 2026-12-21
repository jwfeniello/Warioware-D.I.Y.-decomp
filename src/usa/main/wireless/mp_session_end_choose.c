#include "wwdiy/multiplayer_calls.h"

/* Ends a session as a parent: back to MP_STATE_IDLE once it runs. */
void EndMpParentSession(MpMgr *session)
{
    if (session->error != MP_ERROR_NONE) {
        return;
    }
    session->field23C5 = 1;
    if (GetMpTargetState(session) != MP_STATE_PARENT_MP) {
        return;
    }
    if (session->parentMode == 0) {
        MpAssertFailed(0x162D);
    }
    QueueMpStates(session, MP_STATE_IDLE);
}

/* Ends a session as a child, connected or still searching. */
void EndMpChildSession(MpMgr *session)
{
    if (session->error != MP_ERROR_NONE) {
        return;
    }
    if (GetMpTargetState(session) != MP_STATE_CHILD_MP
        && GetMpTargetState(session) != MP_STATE_SCANNING) {
        return;
    }
    session->field23C6 = 1;
    if (session->childMode == 0) {
        MpAssertFailed(0x16A0);
    }
    QueueMpStates(session, MP_STATE_IDLE);
    ClearMpFoundParents(session);
}

/* Child: chooses found parent `index`, for ConnectToChosenParent. Returns 0
 * if it has gone. */
int ChooseMpParent(MpMgr *session, unsigned index)
{
    MpFoundParent *parent;

    if (index >= MP_MAX_FOUND_PARENTS) {
        MpAssertFailed(0x16CD);
    }
    parent = &session->foundParents[index];
    if (parent->timer <= MP_PARENT_FADING_FRAMES) {
        return 0;
    }
    MI_CpuCopy8(parent, &session->chosenParent, sizeof(MpFoundParent));
    return 1;
}
