/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
extern M2C_UNK * target_020263b8();
extern M2C_UNK * target_02202524();
extern s32 target_02026894();
extern s32 target_0202d95c();
extern s32 target_0202da58();
extern s32 target_020ab570();
extern s32 target_020b6384();
extern s32 target_021de5a8();
extern s32 target_021ee154();
extern s32 target_021fc664();
extern s32 target_021fc6c4();
extern s32 target_02200620();
extern s32 target_0220247c();
extern s32 target_02202954();
extern s32 target_02202ae0();
extern s8 * target_0200c084();
extern s8 * target_0200c3cc();
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_021a2760[];
extern u8 target_021a2b80[];
extern u8 target_021a2b84[];
extern u8 target_021a2b90[];
extern u8 target_021a2bb8[];
extern u8 target_021a2bc8[];
extern u8 target_021a2bd0[];
extern u8 target_021a2bd8[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021cad24[];
extern u8 target_02203b20[];
extern u8 target_02203b28[];
extern u8 target_02203b38[];
extern u8 target_02203b5c[];
extern u8 target_02204fa0[];
extern u8 target_022051b0[];
extern u8 target_022052c8[];
extern u8 target_02205fa0[];
extern u8 target_022082b0[];
extern void * target_021ed528();
extern void * target_021fc8ec();
extern void * target_0220298c();
extern void target_01ff87cc();
extern void target_02005ba4();
extern void target_0200aa2c();
extern void target_0200c250();
extern void target_0200ea20();
extern void target_02011960();
extern void target_0202c25c();
extern void target_02037bd4();
extern void target_02038290();
extern void target_02038514();
extern void target_020386ec();
extern void target_0203d36c();
extern void target_020956d8();
extern void target_0209d000();
extern void target_020ab05c();
extern void target_020b68d0();
extern void target_021de888();
extern void target_021dea28();
extern void target_021debec();
extern void target_021e6ec4();
extern void target_021ed7dc();
extern void target_021eda80();
extern void target_021ede64();
extern void target_021ee264();
extern void target_021efae8();
extern void target_021efc98();
extern void target_021efdc0();
extern void target_021efe84();
extern void target_021efea0();
extern void target_021f007c();
extern void target_021f43c0();
extern void target_021f9d50();
extern void target_021fae40();
extern void target_021fc004();
extern void target_021fc350();
extern void target_021fc71c();
extern void target_021fcb2c();
extern void target_02201554();
extern void target_02201664();
extern void target_0220185c();
extern void target_02201974();
extern void target_02201bec();
extern void target_02201e48();
extern void target_022021d4();
extern void target_022022b0();
extern void target_022026c4();
extern void target_02202a14();
extern void target_02202ec4();
extern void target_02202f1c();
extern void target_022034c8();
extern void target_02203508();

void ov005_021eff84_usa_range_fields(undefined *arg0, undefined *arg1, undefined *arg2, undefined *arg3, byte * slot_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  
  uVar1 = (uint)*slot_4;
  uVar2 = (uint)slot_4[1];
  uVar3 = (uint)slot_4[2];
  if (99 < uVar1) {
    uVar1 = 99;
  }
  if (0xc < uVar2) {
    uVar2 = 0xc;
  }
  if (0x1f < uVar3) {
    uVar3 = 0x1f;
  }
  if (uVar2 < 1U) {
    uVar2 = 1;
  }
  if (uVar3 < 1U) {
    uVar3 = 1;
  }
  if (arg1 != (undefined *)0x0) {
    *(uint *)arg1 = uVar1 + 2000;
  }
  if (arg2 != (undefined *)0x0) {
    *(uint *)arg2 = uVar2;
  }
  if (arg3 != (undefined *)0x0) {
    *(uint *)arg3 = uVar3;
  }
  return;
}
