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
extern M2C_UNK ** target_020079ec();
extern M2C_UNK ** target_02012be8();
extern s32 target_02005c10();
extern s32 target_02032e9c();
extern u8 target_020c1bb0[];
extern void target_020027ec();
extern void target_02002918();
extern void target_020b6c44();

undefined4 * main_02033f20_eur_ghidra(undefined4 *param_1)

{
  *param_1 = ((u32)target_020c1bb0);
  if (param_1[0x45e] != 0) {
    target_020027ec();
    param_1[0x45e] = 0;
  }
  target_02012be8((undefined *)(param_1 + 0x43b));
  target_02005c10((undefined *)(param_1 + 0x434));
  target_02005c10((undefined *)(param_1 + 0x432));
  target_02005c10((undefined *)(param_1 + 0x430));
  target_02005c10((undefined *)(param_1 + 0x42e));
  target_020b6c44((undefined *)(param_1 + 0x426),4,8,target_02005c10);
  target_020079ec((undefined *)(param_1 + 0x423));
  target_020079ec((undefined *)(param_1 + 0x420));
  target_020b6c44((undefined *)(param_1 + 6),0xf,0x118,target_02032e9c);
  target_02002918((undefined *)param_1);
  return param_1;
}

