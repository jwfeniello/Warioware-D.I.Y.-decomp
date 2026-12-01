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
extern s16 target_0200e268();
extern s16 target_0200e290();
extern s32 target_020011ec();
extern s32 target_0200c4e8();
extern s32 target_0200c51c();
extern s32 target_0200c574();
extern s32 target_0200c614();
extern s32 target_0200c6c0();
extern s32 target_0200c734();
extern s32 target_0200c8a8();
extern s32 target_0200cb10();
extern s32 target_0208a1cc();
extern s32 target_020aaedc();
extern s32 target_020ab40c();
extern s32 target_020b2e10();
extern s32 target_020b33bc();
extern s32 target_020b3424();
extern s32 target_020b3860();
extern s32 target_020b3894();
extern s32 target_020b38dc();
extern s32 target_020b3ac8();
extern s8 * target_0200c3cc();
extern u16 * target_02005950();
extern u16 * target_020059b4();
extern u32 * target_0200dc38();
extern u32 target_0200cdc4();
extern u32 target_0200db7c();
extern u32 target_020b7544;
extern u32 target_020ba9c0;
extern u32 target_020c03d8;
extern u32 target_020c04cc;
extern u32 target_020c06dc;
extern u32 target_020c97d8;
extern void * target_02005b54();
extern void * target_0200ccd0();
extern void target_02001304();
extern void target_0200136c();
extern void target_02001c0c();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002840();
extern void target_0200c390();
extern void target_0200ca50();
extern void target_0200cab0();
extern void target_0200cd1c();
extern void target_0200d3d8();
extern void target_0200d6f4();
extern void target_0200d7bc();
extern void target_0200d814();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_020a78d0();
extern void target_020a8c44();
extern void target_020ab428();
extern void target_020ab4f0();
extern void target_020b68d0();


void main_0200c034_usa_ast(undefined *arg0)
{
  int iVar1;
  int iVar2;
  iVar2 = 0;
  *((undefined4 *) arg0) = 0;
  *((undefined4 *) (arg0 + 4)) = 0;
  do
  {
    iVar1 = iVar2 * 4;
    *((undefined4 *) ((arg0 + iVar1) + 8)) = 0;
    iVar2 = iVar2 + 1;
  }
  while (iVar2 < 0x11);
  return;
}



