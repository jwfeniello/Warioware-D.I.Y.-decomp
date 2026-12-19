/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitBackupDevice main_02006cb0_usa_resource_names
#define OS_InitMutex target_02093bcc
#define RetryCardOperation target_020076b4
#define OS_GetLockID target_02092c0c
#define ReadCardHeaderMemoryInfo target_02003110
#define AcquireDeviceLock target_02007780
#define OS_UnlockCard target_02092b9c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern int RetryCardOperation();
extern int OS_GetLockID();
extern int ReadCardHeaderMemoryInfo();
extern void AcquireDeviceLock();
extern void OS_UnlockCard();
extern void OS_InitMutex();

#define OS_LOCK_ID_ERROR (-3)

/* Sets up the backup device: takes a lock ID (OS_GetLockID) and, if one
 * was free, reads the save layout from the card header under the card
 * lock (ready tells whether it was good), initialises the mutex
 * (OS_InitMutex, probably OS_InitMutex) and checks the chip
 * (RetryCardOperation). */
void InitBackupDevice(BackupDevice *device)
{
  int id;
  int ok;
  id = OS_GetLockID((int) device);
  device->lockId = id;
  if (id != OS_LOCK_ID_ERROR)
  {
    AcquireDeviceLock(device);
    ok = ReadCardHeaderMemoryInfo();
    if(ok==0) device->ready=0; else device->ready=1;
    OS_UnlockCard((unsigned short) device->lockId);
    OS_InitMutex(device->mutex);
    RetryCardOperation(device);
  }
}
