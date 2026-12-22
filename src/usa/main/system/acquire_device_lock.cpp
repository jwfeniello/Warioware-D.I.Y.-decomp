#include "wwdiy/system.h"
#include "wwdiy/decls/main_lib_nitro.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
/* OSi_ThreadInfo[1] is the current thread; OS_GetThreadPriority reads a thread's
 * +0x70, its priority (OS_GetThreadPriority). */
extern int OSi_ThreadInfo[];
unsigned OS_GetThreadPriority(int);
int OS_TryLockCard(u16);
}

/* Takes the card bus lock with the device's lock ID (OS_LockCard): a
 * thread of priority 19 or higher (a number of 19 or less) polls with
 * OS_TryLockCard and 5 ms sleeps; a lower-priority one blocks. */
extern "C" void AcquireDeviceLock(BackupDevice *device) {
  if (OS_GetThreadPriority(OSi_ThreadInfo[1]) <= BACKUP_POLL_PRIORITY) {
    while (OS_TryLockCard((u16)device->lockId))
      OS_Sleep(BACKUP_SLEEP_MS);
  } else
    OS_LockCard((u16)device->lockId);
}
