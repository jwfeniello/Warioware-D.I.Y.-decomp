/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryCardOperation main_020076b4_usa_condition
#define RetryCardCommandB5 target_020038a0
#define GetCardStatus_02003acc target_02003acc
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;

extern s32 RetryCardCommandB5();
extern s32 GetCardStatus_02003acc();
extern void AcquireDeviceLock();
extern void UnlockCartridge();

/* Checks the save chip (GetCardStatus_02003acc under the card lock) and,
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
    status = GetCardStatus_02003acc();
    UnlockCartridge((u32)device->lockId & 0xffff);
    if (status == 0) break;
    AcquireDeviceLock(device);
    RetryCardCommandB5();
    UnlockCartridge((u32)device->lockId & 0xffff);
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
