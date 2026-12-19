/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryDeviceTransfer main_02007600_usa_RetryDeviceTransfer
#define GetCardNandError target_02003ab4
#define RetryCardOperation target_020076b4
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define RetryCardCommandB5 target_020038a0
#define ReadCardWithRetry target_02003928
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
void RetryCardOperation(BackupDevice *), AcquireDeviceLock(BackupDevice *),
    UnlockCartridge(u16), RetryCardCommandB5();
int ReadCardWithRetry(void *, unsigned, unsigned, int), GetCardNandError();
}

#define CARD_STATUS_RECOVERABLE 3  /* GetCardNandError: worth a 0xB5 recovery */

/* Reads `size` bytes of the save area at `offset` into `dst` by the CPU
 * (ReadCardWithRetry, under the card lock), after RetryCardOperation
 * checks the chip. A failed read is retried up to 16 times as long as
 * GetCardNandError reports 3, with a 0xB5 recovery (RetryCardCommandB5)
 * between tries. Returns 1 on success, else 0. */
extern "C" int RetryDeviceTransfer(BackupDevice *device, void *dst,
                                   unsigned offset, unsigned size) {
  int ok = 1;
  RetryCardOperation(device);
  for (int i = 0; i < BACKUP_RETRIES; i++) {
    AcquireDeviceLock(device);
    ok = ReadCardWithRetry(dst, offset, size, -1);
    UnlockCartridge((u16)device->lockId);
    if (ok)
      break;
    if (GetCardNandError() == CARD_STATUS_RECOVERABLE) {
      AcquireDeviceLock(device);
      RetryCardCommandB5();
      UnlockCartridge((u16)device->lockId);
    } else
      return 0;
  }
  if (!ok)
    return 0;
  return 1;
}
