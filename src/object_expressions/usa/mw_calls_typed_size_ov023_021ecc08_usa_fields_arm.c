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
extern void target_0200aa2c();
extern void target_0200d814();
extern void target_0200ea20();
extern void target_02010eb0();
extern void target_020118bc();

void ov023_021ecc08_usa_fields(undefined *arg0)

{
  int iVar1;
  
  *(undefined2 *)(arg0 + 0x44328) = 0xdd;
  *(undefined2 *)(arg0 + 0x4432a) = 0x70;
  target_0200ea20(arg0 + 0x44314,1);
  target_0200aa2c(arg0 + 0x443dc,0x16);
  target_0200d814(arg0 + 0x44338);
  *(undefined2 *)(arg0 + 0x44498) = 0x29;
  *(undefined2 *)(arg0 + 0x4449a) = 0x2b;
  target_0200ea20(arg0 + 0x44484,1);
  target_0200aa2c(arg0 + 0x4454c,0x17);
  target_0200d814(arg0 + 0x444a8);
  *(undefined2 *)(arg0 + 0x44608) = 0x2b;
  *(undefined2 *)(arg0 + 0x4460a) = 0x8c;
  target_0200ea20(arg0 + 0x445f4,1);
  target_0200aa2c(arg0 + 0x446bc,0x18);
  target_0200d814(arg0 + 0x44618);
  *(undefined2 *)(arg0 + 0x44778) = 0x87;
  *(undefined2 *)(arg0 + 0x4477a) = 0x6f;
  target_0200ea20(arg0 + 0x44764,1);
  target_0200aa2c(arg0 + 0x4482c,0x11);
  target_0200d814(arg0 + 0x44788);
  *(undefined2 *)(arg0 + 0x448d0) = 0x28;
  *(undefined2 *)(arg0 + 0x44ea8) = 0xb1;
  *(undefined2 *)(arg0 + 0x44eaa) = 0x89;
  target_0200aa2c(arg0 + 0x44f5c,0xe);
  target_0200ea20(arg0 + 0x44e94,1);
  *(undefined2 *)(arg0 + 0x44d38) = 0x7b;
  *(undefined2 *)(arg0 + 0x44d3a) = 0x46;
  target_0200aa2c(arg0 + 0x44dec,0x15);
  target_0200ea20(arg0 + 0x44d24,1);
  target_020118bc(arg0 + 0x451c0,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4532c) = 0x18;
  target_0200aa2c(arg0 + 0x45288,0);
  target_0200ea20(arg0 + 0x451c0,0);
  target_020118bc(arg0 + 0x45330,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4549c) = 0x28;
  target_0200aa2c(arg0 + 0x453f8,0);
  target_0200ea20(arg0 + 0x45330,0);
  target_020118bc(arg0 + 0x454a0,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4560c) = 0x28;
  target_0200aa2c(arg0 + 0x45568,0);
  target_0200ea20(arg0 + 0x454a0,0);
  target_020118bc(arg0 + 0x45610,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4577c) = 0x18;
  target_0200aa2c(arg0 + 0x456d8,0);
  target_0200ea20(arg0 + 0x45610,0);
  iVar1 = 0;
  do {
    target_02010eb0(arg0 + 0x262c,((unsigned char (*)[0x170])(arg0 + 0x44314))[iVar1]);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  target_02010eb0(arg0 + 0x262c,arg0 + 0x44e94);
  target_02010eb0(arg0 + 0x262c,arg0 + 0x44d24);
  target_02010eb0(arg0 + 0x262c,arg0 + 0x451c0);
  target_02010eb0(arg0 + 0x262c,arg0 + 0x45330);
  target_02010eb0(arg0 + 0x262c,arg0 + 0x454a0);
  target_02010eb0(arg0 + 0x262c,arg0 + 0x45610);
  *(undefined4 *)(arg0 + 0x45018) = 0;
  *(undefined4 *)(arg0 + 0x45004) = 0xffffffff;
  *(undefined4 *)(arg0 + 0x45008) = 0xffffffff;
  arg0[0x4501c] = 0;
  arg0[0x46068] = 0;
  return;
}

