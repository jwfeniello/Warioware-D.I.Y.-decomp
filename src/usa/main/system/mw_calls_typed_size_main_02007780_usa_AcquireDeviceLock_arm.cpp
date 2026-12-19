/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcquireDeviceLock main_02007780_usa_AcquireDeviceLock
#define OS_GetThreadPriority target_020936a8
#define OSi_ThreadInfo target_021d4680
#define OS_Sleep target_020936b0
#define LockCartridge target_02092b80
#define TryLockCartridge target_02092bb8
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
/* OSi_ThreadInfo[1] is the current thread; OS_GetThreadPriority reads a thread's
 * +0x70, its priority (OS_GetThreadPriority). */
extern int OSi_ThreadInfo[];
unsigned OS_GetThreadPriority(int);
void OS_Sleep(int), LockCartridge(u16);
int TryLockCartridge(u16);
}

/* Takes the card bus lock with the device's lock ID (OS_LockCard): a
 * thread of priority 19 or higher (a number of 19 or less) polls with
 * OS_TryLockCard and 5 ms sleeps; a lower-priority one blocks. */
extern "C" void AcquireDeviceLock(BackupDevice *device) {
  if (OS_GetThreadPriority(OSi_ThreadInfo[1]) <= BACKUP_POLL_PRIORITY) {
    while (TryLockCartridge((u16)device->lockId))
      OS_Sleep(BACKUP_SLEEP_MS);
  } else
    LockCartridge((u16)device->lockId);
}
