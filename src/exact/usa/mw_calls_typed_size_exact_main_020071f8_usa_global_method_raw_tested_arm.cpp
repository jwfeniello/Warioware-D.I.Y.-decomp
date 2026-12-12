/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCartridgeBackupData main_020071f8_usa_global_method_raw
#define OS_UnlockMutex target_02093c68
#define RetryCardOperation target_020076b4
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define Copy32 target_02095540
#define RetryDeviceTransfer target_02007600
#define TransferCardData target_0200355c
#define OS_LockMutex target_02093be4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 TransferCardData(...);
extern "C" s32 RetryDeviceTransfer(...);
extern "C" s32 RetryCardOperation(...);
extern "C" void AcquireDeviceLock(...);
extern "C" void UnlockCartridge(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void Copy32(...);

struct Object_0219f120 {
    void method_0200355c(s32, s32, s32);
    void method_02093df0(s32);
    void method_02093e0c(s32);
};
extern "C" Object_0219f120 target_0219f120;

extern "C" int ReadCartridgeBackupData(u8 *arg0, u32 arg1, u8 *arg2, u32 arg3)
{
    u32 off;

    if (arg0[0x10d0] == 0)
        return 0;
    OS_LockMutex(arg0 + 0x10d4);
    off = (u32)((s32)arg1 << 21) >> 21;
    if (off != 0) {
        u32 base = (u32)((s32)(arg1 >> 11) << 11);
        target_0219f120.method_02093df0(0x800);
        if (RetryDeviceTransfer(arg0, &target_0219f120, base, 0x800) == 0) {
            OS_UnlockMutex(arg0 + 0x10d4);
            return 0;
        }
        u32 n = off;
        if (arg3 < off)
            n = arg3;
        Copy32(arg2, (u8 *)&target_0219f120 + (0x800 - off), n);
        if (RetryCardOperation(arg0) != 0) {
            AcquireDeviceLock(arg0);
            target_0219f120.method_0200355c(base, 0x800, -1);
            UnlockCartridge((u16)*(u32 *)(arg0 + 0x10cc));
        } else {
            OS_UnlockMutex(arg0 + 0x10d4);
            return 0;
        }
        arg3 -= n;
        arg1 += n;
        arg2 += n;
    }
    if ((u32)((s32)arg3 << 21) >> 21 != 0) {
        for (; arg3 != 0; arg3 -= 0x800, arg1 += 0x800, arg2 += 0x800) {
            if (arg3 < 0x800) {
                target_0219f120.method_02093df0(0x800);
                if (RetryDeviceTransfer(arg0, &target_0219f120, arg1, 0x800) == 0) {
                    OS_UnlockMutex(arg0 + 0x10d4);
                    return 0;
                }
                Copy32(arg2, &target_0219f120, arg3);
                target_0219f120.method_02093e0c(arg3);
                if (RetryCardOperation(arg0) != 0) {
                    AcquireDeviceLock(arg0);
                    target_0219f120.method_0200355c(arg1, 0x800, -1);
                    UnlockCartridge((u16)*(u32 *)(arg0 + 0x10cc));
                } else {
                    OS_UnlockMutex(arg0 + 0x10d4);
                    return 0;
                }
                break;
            }
            Copy32(arg2, &target_0219f120, 0x800);
            target_0219f120.method_02093e0c(0x800);
            if (RetryCardOperation(arg0) != 0) {
                AcquireDeviceLock(arg0);
                target_0219f120.method_0200355c(arg1, 0x800, -1);
                UnlockCartridge((u16)*(u32 *)(arg0 + 0x10cc));
            } else {
                OS_UnlockMutex(arg0 + 0x10d4);
                return 0;
            }
        }
    } else if (arg3 != 0) {
        if (RetryCardOperation(arg0) != 0) {
            AcquireDeviceLock(arg0);
            TransferCardData(arg2, arg1, arg3, -1);
            UnlockCartridge((u16)*(u32 *)(arg0 + 0x10cc));
        } else {
            OS_UnlockMutex(arg0 + 0x10d4);
            return 0;
        }
    }
    OS_UnlockMutex(arg0 + 0x10d4);
    return 1;
}


