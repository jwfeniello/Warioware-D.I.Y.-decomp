/* GameSpy common: end of the task core. */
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
