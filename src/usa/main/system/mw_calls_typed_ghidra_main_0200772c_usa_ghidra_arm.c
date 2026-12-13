/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginBackupRequest main_0200772c_usa_ghidra
#define OS_IsThreadTerminated target_02093410
#define OS_Sleep target_020936b0
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;

extern s32 OS_IsThreadTerminated();
extern s32 OS_Sleep();

/* Waits, sleeping 5 ms at a time, until no worker request runs and the
 * worker thread, if it was created, has ended; then marks the device
 * busy for a new request. */
void BeginBackupRequest(BackupDevice *device)
{
  int ended;

  while ((device->busy != '\0' ||
         ((device->threadId != 0 && (ended = OS_IsThreadTerminated((int)device->thread), ended == 0)))))
  {
    OS_Sleep(BACKUP_SLEEP_MS);
  }
  device->busy = 1;
  return;
}
