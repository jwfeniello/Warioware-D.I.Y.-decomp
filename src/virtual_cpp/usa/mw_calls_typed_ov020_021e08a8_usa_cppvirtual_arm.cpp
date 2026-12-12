/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownSceneThread ov020_021e08a8_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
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
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" s32 FreeHeapLocked(...);
extern "C" s32 WakeThreadIfNotDone(...);
extern "C" s32 OS_IsThreadTerminated(...);
extern "C" s32 WakeThreadLocked(...);

extern "C" void ShutdownSceneThread(int param_1)

{
  int iVar1;
  
  iVar1 = OS_IsThreadTerminated((void *)(param_1 + 0x4122c));
  if (iVar1 == 0) {
    WakeThreadLocked(param_1 + 0x4122c);
    WakeThreadIfNotDone(param_1 + 0x4122c);
  }
  ((DispatchSlot9 *)((param_1 + 0x38)))->method_9();
  if (*(int *)(param_1 + 0x24c8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24c8));
    *(undefined4 *)(param_1 + 0x24c8) = 0;
  }
  if (*(int *)(param_1 + 0x24cc) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24cc));
    *(undefined4 *)(param_1 + 0x24cc) = 0;
  }
  if (*(int *)(param_1 + 0x24d8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24d8));
    *(undefined4 *)(param_1 + 0x24d8) = 0;
  }
  if (*(int *)(param_1 + 0x24dc) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24dc));
    *(undefined4 *)(param_1 + 0x24dc) = 0;
  }
  if (*(int *)(param_1 + 0x24e8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24e8));
    *(undefined4 *)(param_1 + 0x24e8) = 0;
  }
  if (*(int *)(param_1 + 0x24ec) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24ec));
    *(undefined4 *)(param_1 + 0x24ec) = 0;
  }
  if (*(int *)(param_1 + 0x24f8) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24f8));
    *(undefined4 *)(param_1 + 0x24f8) = 0;
  }
  if (*(int *)(param_1 + 0x24fc) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x24fc));
    *(undefined4 *)(param_1 + 0x24fc) = 0;
  }
  if (*(int *)(param_1 + 0x41220) != 0) {
    FreeHeapLocked(*(int *)(param_1 + 0x41220));
    *(undefined4 *)(param_1 + 0x41220) = 0;
  }
  if (*(int *)(param_1 + 0x41214) == 0) {
    return;
  }
  FreeHeapLocked(*(int *)(param_1 + 0x41214));
  *(undefined4 *)(param_1 + 0x41214) = 0;
  return;
}

