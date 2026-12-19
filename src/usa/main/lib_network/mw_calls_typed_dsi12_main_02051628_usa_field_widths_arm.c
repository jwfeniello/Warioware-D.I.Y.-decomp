/* GameSpy common: start of the task core. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreInitialize main_02051628_usa_field_widths
#define gsPlatformUtil_msleep target_020506bc
#define gsiEnterCriticalSection target_0205052c
#define gsiLeaveCriticalSection target_02050538
#define gsiInitializeCriticalSection target_02050520
#define ghttpStartup target_02059fc8
#define atexit target_020a78f4
#define memset target_020a8cb0
#define gsiGetStaticCore target_02051608
#define gsiInterlockedIncrement target_020504d8
#define gsiCoreAtExitShutdown target_02051614
/* NAMES END */
#include "wwdiy/gamespy.h"

void gsiInitializeCriticalSection(void *lock);
void gsiEnterCriticalSection(void *lock);
void gsiLeaveCriticalSection(void *lock);
void gsPlatformUtil_msleep(int milliseconds);
void ghttpStartup(void);
void atexit(void (*function)(void));
void memset(void *memory, int value, unsigned int size);
volatile GSCore *gsiGetStaticCore(void);
int gsiInterlockedIncrement(volatile int *counter);
void gsiCoreAtExitShutdown(void);

#define CORE_POLL_DELAY 100 /* ms */

/* Starts the core for one more user. Waits for a shutdown in progress; the
 * first user creates the lock, clears the task list and starts ghttp, a later
 * one waits until that is done. */
void gsCoreInitialize(void)
{
    volatile GSCore *core = gsiGetStaticCore();

    while (core->isShuttingDown)
        gsPlatformUtil_msleep(CORE_POLL_DELAY);
    if (gsiInterlockedIncrement(&core->refCount) == 1) {
        if (core->isStaticInitialized == 0) {
            gsiInitializeCriticalSection((void *)core->queueLock);
            atexit(gsiCoreAtExitShutdown);
            core->isStaticInitialized = 1;
        }
        gsiEnterCriticalSection((void *)core->queueLock);
        gsiLeaveCriticalSection((void *)core->queueLock);
        while (core->isShuttingDown)
            gsPlatformUtil_msleep(CORE_POLL_DELAY);
        memset((void *)core->tasks, 0, sizeof(core->tasks));
        ghttpStartup();
        core->isInitialized = 1;
        return;
    }
    while (core->isStaticInitialized == 0)
        gsPlatformUtil_msleep(CORE_POLL_DELAY);
    gsiEnterCriticalSection((void *)core->queueLock);
    gsiLeaveCriticalSection((void *)core->queueLock);
    while (core->isInitialized == 0)
        gsPlatformUtil_msleep(CORE_POLL_DELAY);
}
