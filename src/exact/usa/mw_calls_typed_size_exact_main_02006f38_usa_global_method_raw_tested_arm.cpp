/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCartridgeBackupData main_02006f38_usa_global_method_raw
#define OS_UnlockMutex target_02093c68
#define RetryCardOperation target_020076b4
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define MemFill32 target_02095568
#define RetryDeviceTransfer target_02007600
#define OS_LockMutex target_02093be4
/* NAMES END */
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

struct Object_0219f120 {
    u8 data[0x800];
    void method_0200355c(s32, s32, s32);
    void method_02093df0(s32);
};
extern "C" Object_0219f120 target_0219f120;

struct Reader {
    u8 pad[0x10cc];
    u32 id;
    u8 open;
    u8 pad10d1[3];
    u8 lock[4];
};

extern "C" int WriteCartridgeBackupData(Reader *self, u32 pos, u32 size) {
    if (!self->open)
        return 0;
    OS_LockMutex(self->lock);
    u32 off = pos << 21;
    off >>= 21;
    if (off != 0) {
        u32 base = pos / 0x800;
        base *= 0x800;
        target_0219f120.method_02093df0(0x800);
        if (RetryDeviceTransfer(self, &target_0219f120, base, 0x800) == 0) {
            OS_UnlockMutex(self->lock);
            return 0;
        }
        u32 n = off;
        if (size < off)
            n = size;
        MemFill32(0, &target_0219f120.data[0x800 - off], n);
        if (RetryCardOperation(self) != 0) {
            AcquireDeviceLock(self);
            target_0219f120.method_0200355c(base, 0x800, -1);
            UnlockCartridge((u16)self->id);
        } else {
            OS_UnlockMutex(self->lock);
            return 0;
        }
        size -= n;
        pos += n;
    }
    MemFill32(0, &target_0219f120, 0x800);
    while (size != 0) {
        if (size < 0x800) {
            target_0219f120.method_02093df0(0x800);
            if (RetryDeviceTransfer(self, &target_0219f120, pos, 0x800) == 0) {
                OS_UnlockMutex(self->lock);
                return 0;
            }
            MemFill32(0, &target_0219f120, size);
            if (RetryCardOperation(self) != 0) {
                AcquireDeviceLock(self);
                target_0219f120.method_0200355c(pos, 0x800, -1);
                UnlockCartridge((u16)self->id);
            } else {
                OS_UnlockMutex(self->lock);
                return 0;
            }
            break;
        }
        if (RetryCardOperation(self) != 0) {
            AcquireDeviceLock(self);
            target_0219f120.method_0200355c(pos, 0x800, -1);
            UnlockCartridge((u16)self->id);
        } else {
            OS_UnlockMutex(self->lock);
            return 0;
        }
        size -= 0x800;
        pos += 0x800;
    }
    OS_UnlockMutex(self->lock);
    return 1;
}
