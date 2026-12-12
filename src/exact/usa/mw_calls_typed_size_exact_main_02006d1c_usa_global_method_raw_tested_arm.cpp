/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadDeviceDataWithRetry main_02006d1c_usa_global_method_raw
#define OS_UnlockMutex target_02093c68
#define RetryDeviceTransfer target_02007600
#define OS_LockMutex target_02093be4
#define DC_InvalidateRange target_02093df0
#define Copy32 target_02095540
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
extern "C" s32 RetryDeviceTransfer(...);
extern "C" void OS_LockMutex(...);
extern "C" void OS_UnlockMutex(...);
extern "C" void DC_InvalidateRange(...);
extern "C" void Copy32(...);

struct Object_0219f120 {
    void method_02093df0(s32);
    void method_02095540(s32, s32);
};
extern "C" Object_0219f120 target_0219f120;
extern "C" int ReadDeviceDataWithRetry(u8 *arg0, u32 arg1, u8 *arg2, u32 arg3)
{
  u32 off;
  if (arg0[0x10d0] == 0) {
    return 0;
  }
  OS_LockMutex(arg0 + 0x10d4);
  off = arg1 << 23;
  off >>= 23;
  if (off != 0) {
    u32 base = (arg1 >> 9);
    base = (u32)(s32)base * 512;
    target_0219f120.method_02093df0(0x200);
    if (RetryDeviceTransfer(arg0, &target_0219f120, base, 0x200) == 0) {
      OS_UnlockMutex(arg0 + 0x10d4);
      return 0;
    }
    u32 n = 0x200 - off;
    if (arg3 < n) {
      n = arg3;
    }
    Copy32((u8 *)&target_0219f120 + off, arg2, n);
    arg3 -= n;
    arg1 += n;
    arg2 += n;
  }
  u32 rem = arg3 << 23;
  rem = (u32)(s32)(rem >> 23);
  if (rem != 0) {
    while (arg3 != 0) {
      target_0219f120.method_02093df0(0x200);
      if (RetryDeviceTransfer(arg0, &target_0219f120, arg1, 0x200) == 0) {
        OS_UnlockMutex(arg0 + 0x10d4);
        return 0;
      }
      if (arg3 < 0x200) {
        target_0219f120.method_02095540((s32)arg2, (s32)arg3);
        break;
      }
      target_0219f120.method_02095540((s32)arg2, 0x200);
      arg3 -= 0x200;
      arg1 += 0x200;
      arg2 += 0x200;
    }
  } else if (arg3 != 0) {
    DC_InvalidateRange(arg2, arg3);
    if (RetryDeviceTransfer(arg0, arg2, arg1, arg3) == 0) {
      OS_UnlockMutex(arg0 + 0x10d4);
      return 0;
    }
  }
  OS_UnlockMutex(arg0 + 0x10d4);
  return 1;
}
