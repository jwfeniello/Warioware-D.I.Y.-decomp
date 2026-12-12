/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendPxiCommandLocked main_0209b928_usa_lines
#define SetIrqDisableBit target_02094b80
#define SendPxiCommandRetry target_0209bce4
#define DisableIrq target_02094b6c
#define TryAcquireBusyFlag target_0209b568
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
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 TryAcquireBusyFlag();
extern s32 SendPxiCommandRetry();
extern u8 target_021d66cc[];

int SendPxiCommandLocked(int arg0, int arg1, int arg2, int arg3, undefined4 slot_4)

{
  int arg0_00;
  int iVar1;

  
  arg0_00 = DisableIrq();
  iVar1 = TryAcquireBusyFlag();
  if (iVar1 == 0) {
    SetIrqDisableBit(arg0_00);
    return 1;
  }
  (*(s32 *)(target_021d66cc+0x20)) = arg3;
  (*(u32 *)(target_021d66cc+0x24)) = slot_4;
  (*(s32 *)(target_021d66cc+0x28)) = arg2;
  SendPxiCommandRetry(arg0 & 0xffU | 0x2006100);
  SendPxiCommandRetry(arg1 & 0xffffU | 0x1010000);
  SetIrqDisableBit(arg0_00);
  return 0;
}

