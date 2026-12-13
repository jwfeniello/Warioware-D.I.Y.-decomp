/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearBackupData main_02006f38_usa_global_method_raw
#define OS_UnlockMutex target_02093c68
#define RetryCardOperation target_020076b4
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define MemFill32 target_02095568
#define RetryDeviceTransfer target_02007600
#define OS_LockMutex target_02093be4
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 RetryDeviceTransfer(...);
extern "C" s32 RetryCardOperation(...);
extern "C" void AcquireDeviceLock(...);
extern "C" void UnlockCartridge(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void MemFill32(...);

/* gCardSectorBuffer (data_0219f120), one 2 KB page. Calls that take it as
 * their first argument are written as member calls, which link under
 * these names: method_0200355c is TransferCardData(buffer, address, size,
 * channel), which programs pages, and method_02093df0
 * DC_InvalidateRange(buffer, size). */
struct Object_0219f120 {
    u8 data[CARD_PAGE_SIZE];
    void method_0200355c(s32, s32, s32);
    void method_02093df0(s32);
};
extern "C" Object_0219f120 target_0219f120;

#define PAGE CARD_PAGE_SIZE

/* Clears `size` bytes of the save area at `pos` to zero, under the device
 * mutex (the name ClearBackupData is wrong): page by page, a
 * partial page read first and written back. For a start inside a page
 * the bytes cleared are the last min(pos % PAGE, size) of the page, not
 * the ones from pos, as the retail code does. Each page is programmed
 * under the card lock after RetryCardOperation checks the chip. Returns 0
 * when the device is not ready or a step fails, else 1. */
extern "C" int ClearBackupData(BackupDevice *self, u32 pos, u32 size) {
    if (!self->ready)
        return 0;
    OS_LockMutex(self->mutex);
    u32 off = pos << 21;
    off >>= 21;
    if (off != 0) {
        u32 base = pos / PAGE;
        base *= PAGE;
        target_0219f120.method_02093df0(PAGE);
        if (RetryDeviceTransfer(self, &target_0219f120, base, PAGE) == 0) {
            OS_UnlockMutex(self->mutex);
            return 0;
        }
        u32 n = off;
        if (size < off)
            n = size;
        MemFill32(0, &target_0219f120.data[PAGE - off], n);
        if (RetryCardOperation(self) != 0) {
            AcquireDeviceLock(self);
            target_0219f120.method_0200355c(base, PAGE, -1);
            UnlockCartridge((u16)self->lockId);
        } else {
            OS_UnlockMutex(self->mutex);
            return 0;
        }
        size -= n;
        pos += n;
    }
    MemFill32(0, &target_0219f120, PAGE);
    while (size != 0) {
        if (size < PAGE) {
            target_0219f120.method_02093df0(PAGE);
            if (RetryDeviceTransfer(self, &target_0219f120, pos, PAGE) == 0) {
                OS_UnlockMutex(self->mutex);
                return 0;
            }
            MemFill32(0, &target_0219f120, size);
            if (RetryCardOperation(self) != 0) {
                AcquireDeviceLock(self);
                target_0219f120.method_0200355c(pos, PAGE, -1);
                UnlockCartridge((u16)self->lockId);
            } else {
                OS_UnlockMutex(self->mutex);
                return 0;
            }
            break;
        }
        if (RetryCardOperation(self) != 0) {
            AcquireDeviceLock(self);
            target_0219f120.method_0200355c(pos, PAGE, -1);
            UnlockCartridge((u16)self->lockId);
        } else {
            OS_UnlockMutex(self->mutex);
            return 0;
        }
        size -= PAGE;
        pos += PAGE;
    }
    OS_UnlockMutex(self->mutex);
    return 1;
}
