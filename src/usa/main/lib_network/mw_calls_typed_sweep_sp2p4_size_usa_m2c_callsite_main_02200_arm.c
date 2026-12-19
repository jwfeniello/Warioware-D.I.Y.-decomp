/* GameSpy common: end of the task core. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreShutdown main_0205193c_usa_m2c_callsite_sweep_sp2p4_byte_s
#define gsiLeaveCriticalSection target_02050538_a1
#define gsiGetStaticCore target_02051608
#define gsiInterlockedDecrement target_020504fc
#define gsiEnterCriticalSection target_0205052c_a1
#define gsiCoreCancelTask target_02051a64
#define gsCoreThink target_02051894
/* NAMES END */
#include "wwdiy/gamespy.h"

GSCore *gsiGetStaticCore(void);
int gsiInterlockedDecrement(int *counter);
void gsiEnterCriticalSection(void *lock);
void gsiLeaveCriticalSection(void *lock);
void gsiCoreCancelTask(GSTask *task);

/* Gives the core up for one user. The last one cancels all tasks; gsCoreThink
 * then finishes the shutdown. */
void gsCoreShutdown(void)
{
    GSCore *core = gsiGetStaticCore();
    int i;

    if (core->isInitialized == 0)
        return;
    gsiEnterCriticalSection(core->queueLock);
    if (gsiInterlockedDecrement(&core->refCount) != 0) {
        gsiLeaveCriticalSection(core->queueLock);
        return;
    }
    core->isShuttingDown = 1;
    for (i = 0; i < GS_CORE_MAX_TASKS; i++) {
        if (core->tasks[i] != 0)
            gsiCoreCancelTask(core->tasks[i]);
    }
    gsiLeaveCriticalSection(core->queueLock);
}
