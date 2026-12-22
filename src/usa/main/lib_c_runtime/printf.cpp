#pragma optimize_for_size off
#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_nitro.h"

typedef char *va_list;

extern "C" {
extern StdioFile gStdout;
extern OSMutex gFilesRegionMutex;  /* gRegionMutexes[REGION_FILES] */
extern OSThreadInfo OSi_ThreadInfo;
int fwide(StdioFile *file, int orientation);
int OS_TryLockMutex(OSMutex *mutex);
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
