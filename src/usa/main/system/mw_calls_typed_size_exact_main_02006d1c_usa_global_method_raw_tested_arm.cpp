/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadBackupData main_02006d1c_usa_global_method_raw
#define RetryDeviceTransfer target_02007600
#define OS_UnlockMutex target_02093c68
#define DC_InvalidateRange target_02093df0
#define Copy32 target_02095540
#define OS_LockMutex target_02093be4
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" s32 RetryDeviceTransfer(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void DC_InvalidateRange(...);
extern "C" void Copy32(...);

/* gCardSectorBuffer (data_0219f120). Calls that take it as their first
 * argument are written as member calls, which link under these names:
 * method_02093df0 is DC_InvalidateRange(buffer, size) and method_02095540
 * Copy32(buffer, dst, size). */
struct Object_0219f120 {
    void method_02093df0(s32);
    void method_02095540(s32, s32);
};
extern "C" Object_0219f120 target_0219f120;

#define SECTOR CARD_SECTOR_SIZE

/* Reads `size` bytes of the save area at `address` into `dst`, under the
 * device mutex. A start that is not on a 512-byte sector is read through
 * the sector buffer; when the rest is not a whole number of sectors, the
 * rest goes through the buffer a sector at a time, else it is read
 * straight into `dst`. Returns 0 when the device is not ready or a read
 * fails (RetryDeviceTransfer), else 1. */
extern "C" int ReadBackupData(BackupDevice *device, u32 address, u8 *dst, u32 size)
{
  u32 off;
  if (device->ready == 0) {
    return 0;
  }
  OS_LockMutex(device->mutex);
  off = address << 23;
  off >>= 23;                      /* address % SECTOR */
  if (off != 0) {
    u32 base = (address >> 9);
    base = (u32)(s32)base * SECTOR;
    target_0219f120.method_02093df0(SECTOR);
    if (RetryDeviceTransfer(device, &target_0219f120, base, SECTOR) == 0) {
      OS_UnlockMutex(device->mutex);
      return 0;
    }
    u32 n = SECTOR - off;
    if (size < n) {
      n = size;
    }
    Copy32((u8 *)&target_0219f120 + off, dst, n);
    size -= n;
    address += n;
    dst += n;
  }
  u32 rem = size << 23;
  rem = (u32)(s32)(rem >> 23);     /* size % SECTOR */
  if (rem != 0) {
    while (size != 0) {
      target_0219f120.method_02093df0(SECTOR);
      if (RetryDeviceTransfer(device, &target_0219f120, address, SECTOR) == 0) {
        OS_UnlockMutex(device->mutex);
        return 0;
      }
      if (size < SECTOR) {
        target_0219f120.method_02095540((s32)dst, (s32)size);
        break;
      }
      target_0219f120.method_02095540((s32)dst, SECTOR);
      size -= SECTOR;
      address += SECTOR;
      dst += SECTOR;
    }
  } else if (size != 0) {
    DC_InvalidateRange(dst, size);
    if (RetryDeviceTransfer(device, dst, address, size) == 0) {
      OS_UnlockMutex(device->mutex);
      return 0;
    }
  }
  OS_UnlockMutex(device->mutex);
  return 1;
}
