#include "wwdiy/system.h"
#include "wwdiy/decls/main_lib_nitro.h"
typedef unsigned int u32;
typedef int s32;

extern s32 RetryCardCommandB5();
extern s32 ReadCardNandStatusBits();
extern void AcquireDeviceLock();

/* Checks the save chip (ReadCardNandStatusBits under the card lock) and,
 * while it reports a problem, tries a 0xB5 recovery (RetryCardCommandB5),
 * up to 16 times. Returns 1 when the status is 0 (good), else 0. The
 * result goes through a switch as in the matched source. */
int RetryCardOperation(BackupDevice *device)
{
  int status;
  int i;

  status = 0;
  for (i = 0; i < BACKUP_RETRIES; i = i + 1) {
    AcquireDeviceLock(device);
    status = ReadCardNandStatusBits();
    OS_UnlockCard((u32)device->lockId & 0xffff);
    if (status == 0) break;
    AcquireDeviceLock(device);
    RetryCardCommandB5();
    OS_UnlockCard((u32)device->lockId & 0xffff);
  }
  {
      int good;
      switch (status) {
      default:
          good = 0;
          break;
      case 0:
          good = 1;
          break;
      }
      return good;
  }
}
