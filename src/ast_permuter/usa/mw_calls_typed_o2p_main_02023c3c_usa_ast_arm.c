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
extern s32 target_02022cec();
extern s32 target_02023130();
extern s32 target_0202324c();
extern s32 target_0202359c();
extern s32 target_020249b4();
extern s32 target_02024a1c();
extern s32 target_02024aec();
extern s32 target_02024ba8();
extern s32 target_02025094();
extern s32 target_020250c4();
extern s32 target_02093410();
extern s32 target_020934dc();
extern s32 target_020936b0();
extern s32 target_02094b6c();
extern s32 target_02094b80();
extern u32 target_020b7a0c;
extern u32 target_020b7a3c;
extern u32 target_020b7a7c;
extern void target_02020b8c();
extern void target_02020fe4();
extern void target_0202193c();
extern void target_02021960();
extern void target_02021984();
extern void target_020219a8();
extern void target_02023050();
extern void target_020230f0();
extern void target_0202340c();
extern void target_02023524();
extern void target_02023970();
extern void target_020239dc();
extern void target_02023a14();
extern void target_02023c3c();
extern void target_02023d04();
extern void target_02023d6c();
extern void target_0202453c();
extern void target_020245a0();
extern void target_02024660();
extern void target_02024664();
extern void target_02024700();
extern void target_02024728();
extern void target_020248b0();
extern void target_02024900();
extern void target_020262cc();
extern void target_0209561c();


void main_02023c3c_usa_ast(undefined *arg0)
{
  unsigned int new_var;
  int iVar1;
  int iVar2;
  iVar1 = 0;
  do
  {
    *((undefined4 *) ((arg0 + (iVar1 * 4)) + 0xf9c)) = 0;
    new_var = iVar1 * 4;
    iVar2 = iVar1 + 1;
    *((undefined4 *) ((arg0 + new_var) + 0xfac)) = 0;
    iVar1 = iVar2;
  }
  while (iVar2 < 4);
  *((undefined4 *) (arg0 + 0xf80)) = 0;
  return;
}



