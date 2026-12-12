/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuEntryNumberSprites ov002_021e8bb0_usa_guided
#define _s32_div_f target_020b3f68_a2
#define SetControlVisibility target_0200ea20_a2
#define SetEntryAnimation target_02011960_a3
#define RuntimeU32Div target_020b4174_a2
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
extern u64 RuntimeU32Div(u32, u32);
extern void SetControlVisibility(void *, s32);
extern void SetEntryAnimation(void *, s32, s32);

void DrawMenuEntryNumberSprites(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, int slot_5)
{
  int iVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  if ((arg4 == ((void *) 0x0)) || (slot_5 == 0))
  {
    return;
  }
  SetControlVisibility(arg4, 1);
  uVar4 = _s32_div_f((int) arg1, 10);
  SetEntryAnimation(arg4, 0, (int) uVar4);
  SetControlVisibility((void *) (((int) arg4) + 0x170), 1);
  uVar4 = _s32_div_f((int) arg1, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x170), 0, (int) (uVar4 >> 0x20));
  uVar4 = RuntimeU32Div((uint) arg2, 10);
  SetControlVisibility((void *) (((int) arg4) + 0x2e0), (uint) (((int) uVar4) != 0));
  uVar4 = _s32_div_f((int) arg2, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x2e0), 0, (int) uVar4);
  SetControlVisibility((void *) (((int) arg4) + 0x450), 1);
  uVar4 = _s32_div_f((int) arg2, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x450), 0, (int) (uVar4 >> 0x20));
  uVar4 = RuntimeU32Div((uint) arg3, 10);
  SetControlVisibility((void *) (((int) arg4) + 0x5c0), (uint) (((int) uVar4) != 0));
  uVar4 = _s32_div_f((int) arg3, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x5c0), 0, (int) uVar4);
  SetControlVisibility((void *) (((int) arg4) + 0x730), 1);
  uVar4 = _s32_div_f((int) arg3, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x730), 0, (int) (uVar4 >> 0x20));
  iVar3 = 0;
  do
  {
    iVar2 = iVar3;
    iVar2 = iVar2 * 0x170;
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *((s16 *) ((((int) arg4) + iVar2) + 0x14)) = *((s16 *) (slot_5 + iVar1));
  }
  while (iVar3 < 6);
  return;
}



