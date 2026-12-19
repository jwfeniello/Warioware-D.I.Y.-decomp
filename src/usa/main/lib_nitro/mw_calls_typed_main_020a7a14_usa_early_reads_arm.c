/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __exit main_020a7a14_usa_early_reads
#define gExitWork target_021ddc70
#define gRegionDepths target_021ddda4
#define gRegionMutexes target_021dddc8
#define gRegionOwners target_021ddd80
#define fflush target_020a8524
#define OS_TryLockMutex target_02093d00
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define _ExitProcess target_020b687c
#define OSi_ThreadInfo target_021d4680
#define gAtExitFunctions target_021ddc80
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern int fflush(void *file);
extern BOOL OS_TryLockMutex(OSMutex *mutex);
extern void OS_LockMutex(OSMutex *mutex);
extern void OS_UnlockMutex(OSMutex *mutex);
extern void _ExitProcess(void);

extern ExitWork gExitWork;
extern OSThreadInfo OSi_ThreadInfo;
extern OSMutex gRegionMutexes[CRITICAL_REGIONS];
/* gExitWork's table; volatile, as it has to be read before the count is written */
extern void (*volatile gAtExitFunctions[])(void);
extern u32 gRegionOwners[CRITICAL_REGIONS];
extern u32 gRegionDepths[CRITICAL_REGIONS];

/* The id has to be read before the other variables are written. */
#define CURRENT_THREAD_ID (((volatile OSThread *)OSi_ThreadInfo.current)->id)

/* Runs the atexit functions, the last one first, under their lock, then the
 * console's close function. fflush(NULL) writes out all files. Does not
 * return. */
void __exit(int status) {
    void (*function)(void);
    int count;
    u32 depth;

    if (!OS_TryLockMutex(&gRegionMutexes[REGION_ATEXIT])) {
        gRegionOwners[REGION_ATEXIT] = CURRENT_THREAD_ID;
        gRegionDepths[REGION_ATEXIT] = 1;
    } else if (gRegionOwners[REGION_ATEXIT] == CURRENT_THREAD_ID) {
        gRegionDepths[REGION_ATEXIT] += 1;
    } else {
        OS_LockMutex(&gRegionMutexes[REGION_ATEXIT]);
        gRegionOwners[REGION_ATEXIT] = CURRENT_THREAD_ID;
        gRegionDepths[REGION_ATEXIT] = 1;
    }
    if (gExitWork.functionCount > 0) {
        do {
            count = gExitWork.functionCount - 1;
            function = gAtExitFunctions[count];
            gExitWork.functionCount = count;
            function();
        } while (gExitWork.functionCount > 0);
    }
    depth = gRegionDepths[REGION_ATEXIT] - 1;
    gRegionDepths[REGION_ATEXIT] = depth;
    if (depth == 0) {
        OS_UnlockMutex(&gRegionMutexes[REGION_ATEXIT]);
    }
    if (gExitWork.closeConsole != NULL) {
        gExitWork.closeConsole();
        gExitWork.closeConsole = NULL;
    }
    fflush(NULL);
    _ExitProcess();
}
