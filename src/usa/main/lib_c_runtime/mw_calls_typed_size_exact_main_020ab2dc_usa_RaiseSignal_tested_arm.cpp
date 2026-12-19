/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define raise main_020ab2dc_usa_RaiseSignal
#define gRegionDepths target_021ddda4
#define gSignalRegionMutex target_021dde70
#define gRegionOwners target_021ddd80
#define gSignalHandlers target_021de1a4
#define OSi_ThreadInfo target_021d4680
#define OS_TryLockMutex target_02093d00
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define exit target_020a79c8
/* NAMES END */
#pragma optimize_for_size off
#include "wwdiy/nitro_libs.h"

typedef void (*SignalHandler)(int signal);
#define SIGNAL_DEFAULT ((SignalHandler)0)
#define SIGNAL_IGNORE ((SignalHandler)1)
#define SIGNALS 7
#define SIGABRT 1

extern "C" {
extern OSMutex gSignalRegionMutex; /* gRegionMutexes[REGION_SIGNAL] */
extern int gRegionOwners[CRITICAL_REGIONS];
extern int gRegionDepths[CRITICAL_REGIONS];
extern u8 OSi_ThreadInfo[];
extern SignalHandler gSignalHandlers[SIGNALS];
int OS_TryLockMutex(OSMutex *mutex);
void OS_LockMutex(OSMutex *mutex);
void OS_UnlockMutex(OSMutex *mutex);
void exit(int status);
}

#pragma always_inline on
#define CURRENT_THREAD_ID ((int)(*(OSThread **)(OSi_ThreadInfo + 4))->id)

/* Only one of the three reads of the ID goes through a function; the code
 * shows the difference. */
static inline int CurrentThreadId() {
    return CURRENT_THREAD_ID;
}

static inline void EnterRegion(int region) {
    if (!OS_TryLockMutex(&gSignalRegionMutex)) {
        gRegionOwners[region] = CURRENT_THREAD_ID;
        gRegionDepths[region] = 1;
    } else if (gRegionOwners[region] == CurrentThreadId()) {
        gRegionDepths[region]++;
    } else {
        OS_LockMutex(&gSignalRegionMutex);
        gRegionOwners[region] = CURRENT_THREAD_ID;
        gRegionDepths[region] = 1;
    }
}

static inline void LeaveRegion(int region) {
    if (--gRegionDepths[region] == 0) {
        OS_UnlockMutex(&gSignalRegionMutex);
    }
}

/* Reports an error by its signal number. A handler runs once and is then
 * taken out; without one the program ends, except for SIGABRT, after which
 * abort() ends it itself. */
extern "C" int raise(int signal) {
    if (signal < 1 || signal > SIGNALS) {
        return -1;
    }
    EnterRegion(REGION_SIGNAL);
    SignalHandler handler = gSignalHandlers[signal - 1];
    if (handler != SIGNAL_IGNORE) {
        gSignalHandlers[signal - 1] = SIGNAL_DEFAULT;
    }
    LeaveRegion(REGION_SIGNAL);
    if (handler == SIGNAL_IGNORE || (!handler && signal == SIGABRT)) {
        return 0;
    }
    if (!handler) {
        exit(0);
    }
    handler(signal);
    return 0;
}
