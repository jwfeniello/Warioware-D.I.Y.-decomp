/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define printf main_020aaedc_usa_Printf
#define gRegionDepths target_021ddda4
#define gFilesRegionMutex target_021dde10
#define gRegionOwners target_021ddd80
#define OSi_ThreadInfo target_021d4680
#define gStdout target_020c806c
#define fwide target_020ad0b8
#define OS_TryLockMutex target_02093d00
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define __pformatter target_020aa648
#define __FileWrite target_020aae6c
/* NAMES END */
#pragma optimize_for_size off
#include "wwdiy/nitro_libs.h"

typedef char *va_list;

extern "C" {
extern StdioFile gStdout;
extern OSMutex gFilesRegionMutex;  /* gRegionMutexes[REGION_FILES] */
extern u32 gRegionOwners[CRITICAL_REGIONS];
extern u32 gRegionDepths[CRITICAL_REGIONS];
extern OSThreadInfo OSi_ThreadInfo;
int fwide(StdioFile *file, int orientation);
int OS_TryLockMutex(OSMutex *mutex);
void OS_LockMutex(OSMutex *mutex);
void OS_UnlockMutex(OSMutex *mutex);
int __pformatter(void *write, void *target, const char *format, va_list arguments);
void __FileWrite(void);
}

/* Writes formatted text to the console, with the files locked against other
 * threads. Returns its length, -1 if the console is set to wide characters. */
extern "C" int printf(const char *format, ...) {
    int result;

    if (fwide(&gStdout, -1) >= 0) {
        return -1;
    }
    if (OS_TryLockMutex(&gFilesRegionMutex) == 0) {
        gRegionOwners[REGION_FILES] = OSi_ThreadInfo.current->id;
        gRegionDepths[REGION_FILES] = 1;
    } else if (gRegionOwners[REGION_FILES] == OSi_ThreadInfo.current->id) {
        gRegionDepths[REGION_FILES]++;
    } else {
        OS_LockMutex(&gFilesRegionMutex);
        gRegionOwners[REGION_FILES] = OSi_ThreadInfo.current->id;
        gRegionDepths[REGION_FILES] = 1;
    }
    va_list arguments = (char *)((u32)&format & ~3u) + 4;
    result = __pformatter((void *)__FileWrite, &gStdout, format, arguments);
    if (--gRegionDepths[REGION_FILES] == 0) {
        OS_UnlockMutex(&gFilesRegionMutex);
    }
    return result;
}
