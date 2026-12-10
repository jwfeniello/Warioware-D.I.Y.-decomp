/* ARM9 services referenced by the sound libraries but not used when the
   sound archive is held in memory and no streams play. Declared without
   the SDK headers so exact prototypes do not matter. */
#include <string.h>
int FS_ConvertPathToFileID() { return 0; }
void FS_InitFile() {}
int FS_OpenFileFast() { return 0; }
int FS_ReadFile() { return -1; }
int FS_SeekFile() { return 0; }
void MI_CpuCopy8(const void *src, void *dst, unsigned n) { memmove(dst, src, n); }
void MI_CpuFill8(void *dst, unsigned char v, unsigned n) { memset(dst, v, n); }
void NNS_SndArcStrmStopAll() {}
void NNSi_SndArcStrmMain() {}
void *OS_AllocFromHeap() { return 0; }
void OS_FreeToHeap() {}
void OS_CreateThread() {}
void OS_JoinThread() {}
void OS_WakeupThreadDirect() {}
int OS_IsRunOnEmulator() { return 0; }
void PM_AppendPostSleepCallback() {}
void PM_PrependPreSleepCallback() {}
