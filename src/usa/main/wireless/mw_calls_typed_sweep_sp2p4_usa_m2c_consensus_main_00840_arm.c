/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndMpParentSession main_0201dd94_usa_m2c_consensus_sweep_sp2p4_natural
#define EndMpChildSession main_0201def8_usa_m2c_consensus_sweep_sp2p4_natural
#define ChooseMpParent main_0201dffc_usa_m2c_consensus_sweep_sp2p4_byte
#define GetMpTargetState target_0201e430
#define MpAssertFailed target_0201856c
#define QueueMpStates target_0201e300
#define ClearMpFoundParents target_0201ea74
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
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
