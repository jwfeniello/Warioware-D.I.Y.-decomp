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
#define TransferCardData target_0200355c
#define DC_InvalidateRange target_02093df0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern "C" s32 TransferCardData(...);
extern "C" s32 RetryDeviceTransfer(...);
extern "C" s32 RetryCardOperation(...);
extern "C" void AcquireDeviceLock(...);
extern "C" void UnlockCartridge(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void DC_InvalidateRange(...);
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
