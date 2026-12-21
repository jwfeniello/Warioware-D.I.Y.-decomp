#include "wwdiy/nitro_libs.h"

extern OSThreadInfo OSi_ThreadInfo;
extern OSMutex gRegionMutexes[CRITICAL_REGIONS];
extern s32 gRegionOwners[CRITICAL_REGIONS];
extern s32 gRegionDepths[CRITICAL_REGIONS];
extern float gFloatNan;

extern BOOL OS_TryLockMutex(OSMutex *mutex);
extern void OS_LockMutex(OSMutex *mutex);
extern void OS_UnlockMutex(OSMutex *mutex);
extern void MATHi_CRC8Update(const u8 *table, u8 *sum, const void *data, u32 size);
extern void MATHi_CRC16UpdateRev(const u16 *table, u16 *sum, const void *data, u32 size);
extern int __register_atexit(void (*function)(void));

u8 MATH_CalcCRC8(const u8 *table, const void *data, u32 size) {
    u8 sum = 0;

    MATHi_CRC8Update(table, &sum, data, size);
    return sum;
}

int STD_GetStringLength(const s8 *text) {
    int length = 0;

    if (*text != '\0') {
        do {
            length++;
        } while (text[length] != '\0');
    }
    return length;
}

/* Has a function called when the program ends. The table is locked; the owner
 * and depth let a thread that has the lock call this again. */
int atexit(void (*function)(void)) {
    int result;

    if (!OS_TryLockMutex(&gRegionMutexes[REGION_ATEXIT])) {
        gRegionOwners[REGION_ATEXIT] = OSi_ThreadInfo.current->id;
        gRegionDepths[REGION_ATEXIT] = 1;
    } else if (gRegionOwners[REGION_ATEXIT] == OSi_ThreadInfo.current->id) {
        gRegionDepths[REGION_ATEXIT]++;
    } else {
        OS_LockMutex(&gRegionMutexes[REGION_ATEXIT]);
        gRegionOwners[REGION_ATEXIT] = OSi_ThreadInfo.current->id;
        gRegionDepths[REGION_ATEXIT] = 1;
    }
    result = __register_atexit(function);
    if (--gRegionDepths[REGION_ATEXIT] == 0) {
        OS_UnlockMutex(&gRegionMutexes[REGION_ATEXIT]);
    }
    return result;
}

u16 MATH_CalcCRC16(const u16 *table, const void *data, u32 size) {
    u16 sum = 0;

    MATHi_CRC16UpdateRev(table, &sum, data, size);
    return sum;
}

/* Not a number. */
double nan(const char *unused) {
    return gFloatNan;
}

/* Tab, line feed, vertical tab, form feed, carriage return or space. */
BOOL STDi_IsSpace(char character) {
    u32 fromTab = character - '\t';
    BOOL isSpace = FALSE;

    if (fromTab > ' ' - '\t') {
        return FALSE;
    }
    if ((1 << (' ' - '\t') | 0x1F) & (1 << fromTab)) {
        isSpace = TRUE;
    }
    return isSpace;
}
