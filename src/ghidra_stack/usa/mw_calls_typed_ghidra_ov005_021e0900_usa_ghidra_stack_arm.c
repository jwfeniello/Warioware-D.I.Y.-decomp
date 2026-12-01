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
extern u8 target_020c0b78[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a2b34[];
extern void target_0200274c();
extern void target_02005bb0();
extern void target_0200620c();
extern void target_0201db08();
extern void target_020402b8();
extern void target_021e0aa8();
extern void target_021e3c58();
extern void target_021e3e18();

void ov005_021e0900_usa_ghidra_stack(undefined *arg0)

{
  target_021e3c58(arg0);
  target_02005bb0(arg0 + 0x4bb80,0xf);
  target_0200620c((undefined *)((u32)target_020ca010),(*(s32 *)(target_0219f010+0xdc)),0);
  target_0201db08((*(u32 * *)target_021a2b34));
  target_020402b8((int)(arg0 + 0x191f4));
  target_021e3e18(arg0);
  if (*(int *)(arg0 + 0x39fac) != 0) {
    target_0200274c();
    *(undefined4 *)(arg0 + 0x39fac) = 0;
  }
  if (*(int *)(arg0 + 0x39fb0) != 0) {
    target_0200274c();
    *(undefined4 *)(arg0 + 0x39fb0) = 0;
  }
  if ((*(s32 *)target_020c0b78) == 3) {
    target_021e0aa8();
    return;
  }
  return;
}

