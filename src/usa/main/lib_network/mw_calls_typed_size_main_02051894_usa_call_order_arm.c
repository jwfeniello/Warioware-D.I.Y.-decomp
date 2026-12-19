/* GameSpy common: the task loop of the core. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreThink main_02051894_usa_call_order
#define current_time target_02050664
#define gsiEnterCriticalSection target_0205052c
#define gsiLeaveCriticalSection target_02050538
#define ghttpCleanup target_0205a01c
#define gsiGetStaticCore target_02051608
#define gsCoreTaskThink target_02051770
/* NAMES END */
#include "wwdiy/gamespy.h"

void gsiEnterCriticalSection(void *lock);
void gsiLeaveCriticalSection(void *lock);
void ghttpCleanup(void);
GSCore *gsiGetStaticCore(void);
int gsCoreTaskThink(GSTask *task);
unsigned int current_time(void);

/* Runs the tasks for up to maxTime milliseconds (0 = each once). When a
 * shutdown is pending and no task is left, it stops ghttp and is finished. */
void gsCoreThink(unsigned int maxTime)
{
    GSCore *core = gsiGetStaticCore();
    int i;
    unsigned int startTime;
    int isEmpty = 1;
    GSTask *task;

    if (core->isInitialized == 0)
        return;
    gsiEnterCriticalSection(core->queueLock);
    startTime = current_time();
    i = 0;
    do {
        task = core->tasks[i];
        if (task != 0) {
            isEmpty = 0;
            if (task->autoThink == 1)
                gsCoreTaskThink(task);
        }
        if (maxTime != 0 && current_time() - startTime > maxTime)
            break;
        i++;
    } while (i < GS_CORE_MAX_TASKS);
    if (core->isShuttingDown && isEmpty) {
        ghttpCleanup();
        core->isShuttingDown = 0;
    }
    gsiLeaveCriticalSection(core->queueLock);
}
