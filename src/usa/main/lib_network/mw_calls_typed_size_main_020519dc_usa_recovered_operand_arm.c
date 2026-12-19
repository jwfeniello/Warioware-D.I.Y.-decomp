/* GameSpy common: start of a core task. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiCoreExecuteTask main_020519dc_usa_recovered_operand
#define gsiGetStaticCore target_02051608
#define current_time target_02050664_a2485757849
#define gsiEnterCriticalSection target_0205052c_a1
#define gsiLeaveCriticalSection target_02050538_a2
#define gsCoreThink target_02051894
/* NAMES END */
#include "wwdiy/gamespy.h"

GSCore *gsiGetStaticCore(void);
unsigned int current_time(void);
void gsiEnterCriticalSection(void *lock);
void gsiLeaveCriticalSection(void *lock);

/* Starts a task with a timeout in milliseconds (0 = none) and puts it in a
 * free place of the list that gsCoreThink goes through. */
void gsiCoreExecuteTask(GSTask *task, unsigned int timeout)
{
    GSCore *core = gsiGetStaticCore();
    int freeIndex = -1;
    int i;

    task->isCallbackPending = 1;
    task->isStarted = 1;
    task->isRunning = 1;
    task->timeout = timeout;
    task->startTime = current_time();
    if (task->execute != 0)
        task->execute(task->data);
    gsiEnterCriticalSection(core->queueLock);
    i = 0;
    do {
        if (core->tasks[i] == 0) {
            freeIndex = i;
            break;
        }
        i++;
    } while (i < GS_CORE_MAX_TASKS);
    core->tasks[freeIndex] = task;
    gsiLeaveCriticalSection(core->queueLock);
}
