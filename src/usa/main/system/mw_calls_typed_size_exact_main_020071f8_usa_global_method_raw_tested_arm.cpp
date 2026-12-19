/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteBackupData main_020071f8_usa_global_method_raw
#define OS_UnlockMutex target_02093c68
#define RetryCardOperation target_020076b4
#define AcquireDeviceLock target_02007780
#define OS_UnlockCard target_02092b9c
#define MIi_CpuCopy32 target_02095540
#define WriteCardData target_0200355c
#define RetryDeviceTransfer target_02007600
#define OS_LockMutex target_02093be4
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 WriteCardData(...);
extern "C" s32 RetryDeviceTransfer(...);
extern "C" s32 RetryCardOperation(...);
extern "C" void AcquireDeviceLock(...);
extern "C" void OS_UnlockCard(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void MIi_CpuCopy32(...);

/* gCardSectorBuffer (data_0219f120), one 2 KB page. Calls that take it as
 * their first argument are written as member calls, which link under
 * these names: method_0200355c is WriteCardData(buffer, address, size,
 * channel), which programs pages, method_02093df0
 * DC_InvalidateRange(buffer, size) and method_02093e0c
 * DC_StoreRange(buffer, size). */
struct Object_0219f120 {
    void method_0200355c(s32, s32, s32);
    void method_02093df0(s32);
    void method_02093e0c(s32);
};
extern "C" Object_0219f120 target_0219f120;

#define PAGE CARD_PAGE_SIZE

/* Writes `size` bytes from `src` to the save area at `pos`, under the
 * device mutex (the name WriteBackupData is wrong). A start
 * inside a page and an end that is not a whole number of pages go
 * through the page buffer (the page is read first); for the start the
 * bytes written are the last min(pos % PAGE, size) of the page, not the
 * ones from pos, as the retail code does. When `size` is a whole number
 * of pages the rest is programmed straight from `src`. Each program runs
 * under the card lock after RetryCardOperation checks the chip. Returns 0
 * when the device is not ready or a step fails, else 1. */
extern "C" int WriteBackupData(BackupDevice *device, u32 pos, u8 *src, u32 size)
{
    u32 off;

    if (device->ready == 0)
        return 0;
    OS_LockMutex(device->mutex);
    off = (u32)((s32)pos << 21) >> 21;
    if (off != 0) {
        u32 base = (u32)((s32)(pos >> 11) << 11);
        target_0219f120.method_02093df0(PAGE);
        if (RetryDeviceTransfer(device, &target_0219f120, base, PAGE) == 0) {
            OS_UnlockMutex(device->mutex);
            return 0;
        }
        u32 n = off;
        if (size < off)
            n = size;
        MIi_CpuCopy32(src, (u8 *)&target_0219f120 + (PAGE - off), n);
        if (RetryCardOperation(device) != 0) {
            AcquireDeviceLock(device);
            target_0219f120.method_0200355c(base, PAGE, -1);
            OS_UnlockCard((u16)device->lockId);
        } else {
            OS_UnlockMutex(device->mutex);
            return 0;
        }
        size -= n;
        pos += n;
        src += n;
    }
    if ((u32)((s32)size << 21) >> 21 != 0) {
        for (; size != 0; size -= PAGE, pos += PAGE, src += PAGE) {
            if (size < PAGE) {
                target_0219f120.method_02093df0(PAGE);
                if (RetryDeviceTransfer(device, &target_0219f120, pos, PAGE) == 0) {
                    OS_UnlockMutex(device->mutex);
                    return 0;
                }
                MIi_CpuCopy32(src, &target_0219f120, size);
                target_0219f120.method_02093e0c(size);
                if (RetryCardOperation(device) != 0) {
                    AcquireDeviceLock(device);
                    target_0219f120.method_0200355c(pos, PAGE, -1);
                    OS_UnlockCard((u16)device->lockId);
                } else {
                    OS_UnlockMutex(device->mutex);
                    return 0;
                }
                break;
            }
            MIi_CpuCopy32(src, &target_0219f120, PAGE);
            target_0219f120.method_02093e0c(PAGE);
            if (RetryCardOperation(device) != 0) {
                AcquireDeviceLock(device);
                target_0219f120.method_0200355c(pos, PAGE, -1);
                OS_UnlockCard((u16)device->lockId);
            } else {
                OS_UnlockMutex(device->mutex);
                return 0;
            }
        }
    } else if (size != 0) {
        if (RetryCardOperation(device) != 0) {
            AcquireDeviceLock(device);
            WriteCardData(src, pos, size, -1);
            OS_UnlockCard((u16)device->lockId);
        } else {
            OS_UnlockMutex(device->mutex);
            return 0;
        }
    }
    OS_UnlockMutex(device->mutex);
    return 1;
}

