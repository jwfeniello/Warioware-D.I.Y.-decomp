/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMpParentSession main_0201dce8_usa_StartChannelSession
#define GetMpTargetState target_0201e430
#define IsMpStepPending target_0201e46c
#define QueueMpStates target_0201e300
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8; typedef unsigned int u32;
extern "C" int GetMpTargetState(MpMgr *);
extern "C" int IsMpStepPending(MpMgr *);
extern "C" void QueueMpStates(MpMgr *, int);
extern "C" u32 OS_DisableInterrupts(void);
extern "C" void OS_RestoreInterrupts(u32);
extern "C" void MI_CpuCopy8(const void *, void *, u32);

/* Starts a parent session: from an idle session with no step in progress,
 * queues the steps to MP_STATE_PARENT_MP. When they were queued, sets
 * parent mode, stores `value` as sessionValue and as the first word of
 * the beacon game info (staged for WM_SetGameInfo), and `flag` in
 * field1A60 and acceptingChildren. Returns 1 when started. The interrupt
 * state is kept in a volatile local, as matched. */
extern "C" int StartMpParentSession(MpMgr *session, u32 value, u8 flag)
{
    if (GetMpTargetState(session) == MP_STATE_IDLE && IsMpStepPending(session) == 0) {
        QueueMpStates(session, MP_STATE_PARENT_MP);
        if (GetMpTargetState(session) == MP_STATE_PARENT_MP) {
            volatile u32 irq = OS_DisableInterrupts();
            session->parentMode = 1;
            session->sessionValue = value;
            session->field1A60 = flag;
            session->acceptingChildren = flag;
            *(u32 *)session->gameInfo = value;
            session->gameInfoChanged = 1;
            MI_CpuCopy8(session->gameInfo, session->stagedGameInfo, MP_GAME_INFO_SIZE);
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    return 0;
}
