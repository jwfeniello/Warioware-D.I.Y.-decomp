/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitLidCallbacks main_02026910_usa_ghidra
#define InitLidState target_0202695c
#define SetByteFlagTrue target_02026df8
#define SetByteFlagFalse target_02026e04
#define InitOsTimerSubsystem target_0209b6b0
#define FreeToHeapA0B70_0209c3a8 target_0209c3a8
#define FreeToHeapA0B70_0209c3d8 target_0209c3d8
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
extern s32 InitLidState();
extern s32 SetByteFlagTrue();
extern s32 SetByteFlagFalse();
extern s32 InitOsTimerSubsystem();
extern s32 FreeToHeapA0B70_0209c3a8();
extern s32 FreeToHeapA0B70_0209c3d8();

int InitLidCallbacks(int arg0)

{
  int iVar1;
  
  InitOsTimerSubsystem();
  InitLidState(arg0);
  *(code **)(arg0 + 8) = SetByteFlagTrue;
  *(int *)(arg0 + 0xc) = arg0 + 4;
  *(code **)(arg0 + 0x14) = SetByteFlagFalse;
  *(int *)(arg0 + 0x18) = arg0 + 4;
  FreeToHeapA0B70_0209c3a8(arg0 + 8);
  iVar1 = FreeToHeapA0B70_0209c3d8(arg0 + 0x14);
  return iVar1;
}

