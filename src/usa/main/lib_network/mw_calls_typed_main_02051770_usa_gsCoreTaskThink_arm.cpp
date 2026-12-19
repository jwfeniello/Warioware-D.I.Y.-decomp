/* GameSpy common: one step of a core task. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreTaskThink main_02051770_usa_gsCoreTaskThink
#define gsiCoreTaskDispatchCallback target_02051740
#define gsiGetStaticCore target_02051608
#define current_time target_02050664
#define gsiCoreCancelTask target_02051a64
#define gsiEnterCriticalSection target_0205052c
#define gsiLeaveCriticalSection target_02050538
#define gsifree target_0205122c
/* NAMES END */
#include "wwdiy/gamespy.h"

extern "C" {
GSCore *gsiGetStaticCore(void);
unsigned int current_time(void);
void gsiCoreCancelTask(GSTask *task);
void gsiCoreTaskDispatchCallback(GSTask *task, int result);
void gsiEnterCriticalSection(void *lock);
void gsiLeaveCriticalSection(void *lock);
void gsifree(GSTask *task);
}

/* Lets a task work on. One that takes longer than its timeout is canceled and
 * reports GSTaskResult_TimedOut; one that is done reports its result and, as
 * soon as its cleanup succeeds, leaves the list and is freed. */
extern "C" int gsCoreTaskThink(GSTask *task)
{
    GSCore *core = gsiGetStaticCore();
    int result = GSTaskResult_None;

    if (!task)
        return GSTaskResult_Finished;
    if (task->isRunning && task->think)
        result = task->think(task->data);
    if (!task->isCanceled && result == GSTaskResult_InProgress) {
        if (task->timeout && current_time() - task->startTime > task->timeout) {
            gsiCoreCancelTask(task);
            gsiCoreTaskDispatchCallback(task, GSTaskResult_TimedOut);
        }
    } else if (result != GSTaskResult_InProgress) {
        int isCleanedUp = 1;
        if (task->isRunning) {
            gsiCoreTaskDispatchCallback(task, result);
            task->isRunning = 0;
        }
        if (task->cleanup)
            isCleanedUp = task->cleanup(task->data);
        if (isCleanedUp) {
            gsiEnterCriticalSection(core->queueLock);
            for (int i = 0; i < GS_CORE_MAX_TASKS; i++) {
                if (core->tasks[i] == task) {
                    core->tasks[i] = 0;
                    gsifree(task);
                    break;
                }
            }
            gsiLeaveCriticalSection(core->queueLock);
            return GSTaskResult_Finished;
        }
    }
    return GSTaskResult_InProgress;
}
