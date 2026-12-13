/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitBackupDevice main_02006cb0_usa_resource_names
#define RetryCardOperation target_020076b4
#define ClearQuad_02093bcc target_02093bcc
#define AllocLowestFreeLockId target_02092c0c
#define ReadCardHeaderMemoryInfo target_02003110
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern int RetryCardOperation();
extern int AllocLowestFreeLockId();
extern int ReadCardHeaderMemoryInfo();
extern void AcquireDeviceLock();
extern void UnlockCartridge();
extern void ClearQuad_02093bcc();

#define OS_LOCK_ID_ERROR (-3)

/* Sets up the backup device: takes a lock ID (OS_GetLockID) and, if one
 * was free, reads the save layout from the card header under the card
 * lock (ready tells whether it was good), initialises the mutex
 * (ClearQuad_02093bcc, probably OS_InitMutex) and checks the chip
 * (RetryCardOperation). */
void InitBackupDevice(BackupDevice *device)
{
  int id;
  int ok;
  id = AllocLowestFreeLockId((int) device);
  device->lockId = id;
  if (id != OS_LOCK_ID_ERROR)
  {
    AcquireDeviceLock(device);
    ok = ReadCardHeaderMemoryInfo();
    if(ok==0) device->ready=0; else device->ready=1;
    UnlockCartridge((unsigned short) device->lockId);
    ClearQuad_02093bcc(device->mutex);
    RetryCardOperation(device);
  }
}
