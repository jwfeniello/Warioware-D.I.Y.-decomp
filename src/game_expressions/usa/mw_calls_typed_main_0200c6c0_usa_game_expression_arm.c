/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EvaluateCubicCurve main_0200c6c0_usa_game_expression
#define _s32_div_f target_020b3f68_a2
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
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern u64 _s32_div_f(s32, s32);
s64 target_020b3d50(s64,s64);

int EvaluateCubicCurve(int arg0,ushort arg1,int arg2,int arg3,int arg4)

{
  longlong lVar1;
  int iVar2;
  int arg1_00;
  ulonglong uVar3;
  ulonglong uVar4;
  
  iVar2 = arg0 - arg2;
  arg1_00 = arg2 - (uint)arg1;
  uVar3 = _s32_div_f(iVar2 * 0x3000,arg1_00);
  uVar4 = _s32_div_f(iVar2 * iVar2 * 0x1000,arg1_00);
  uVar4 = _s32_div_f((int)uVar4,arg1_00);
  iVar2 = ((int)uVar3 + 0x2000) * (int)uVar4;
  lVar1 = (longlong)(arg4 - arg3) *
          (longlong)(((int)(iVar2 + ((uint)(iVar2 >> 0xb) >> 0x14)) >> 0xc) + 0x1000);
  s64 value = target_020b3d50(lVar1, 0x1000);
  return (int)((s64)arg3 + value);
}

