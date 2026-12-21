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
extern u32 * target_0200b328();
extern u32 * target_0200b400();
extern u8 target_021a176c[];
extern u8 target_021a1870[];
extern u8 target_021f1ab8[];
extern u8 target_021f1cec[];
extern u8 target_021f1cfc[];
extern u8 target_021f1d10[];
extern u8 target_021f1d20[];
extern void target_0200136c();
extern void target_020027ec();
extern void target_02007e80();
extern void target_02007fa8();
extern void target_020081f4();
extern void target_0200ad00();
extern void target_0200b090();

void ov004_021e3ccc_eur_ghidra(undefined *arg0)

{
  undefined *puVar1;
  
  target_0200136c((undefined *)((u32)target_021f1ab8));
  target_02007e80((undefined *)((u32)target_021a176c));
  target_020081f4(0x18);
  target_020081f4(0x28);
  target_0200ad00((undefined *)((u32)target_021a1870));
  if (*(int *)(arg0 + 0x2c40) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x2c40) = 0;
  }
  if (*(int *)(arg0 + 0x2c44) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x2c44) = 0;
  }
  target_02007fa8((undefined *)((u32)target_021a176c),0x38,(undefined *)((u32)target_021f1cec),0);
  target_0200b090(0x30,(undefined *)((u32)target_021f1cfc),0,1);
  puVar1 = target_0200b328(arg0 + 0x2c48,(undefined *)((u32)target_021f1d10),0);
  *(undefined **)(arg0 + 0x2c40) = puVar1;
  puVar1 = target_0200b400(arg0 + 0x2c4c,(undefined *)((u32)target_021f1d20),0);
  *(undefined **)(arg0 + 0x2c44) = puVar1;
  return;
}

