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
extern s32 target_020011ec();
extern s32 target_02008ac0();
extern s32 target_0200967c();
extern s32 target_02009ee8();
extern s32 target_020884bc();
extern s32 target_02088554();
extern s32 target_020885a0();
extern s32 target_020892c4();
extern s32 target_02089364();
extern s32 target_020896ec();
extern s32 target_02089710();
extern s32 target_02089b5c();
extern s32 target_0208a018();
extern s32 target_0208a060();
extern s32 target_02090f3c();
extern s32 target_02090f70();
extern s32 target_02090f90();
extern s32 target_02090fc4();
extern s32 target_02090fe4();
extern s32 target_02091068();
extern s32 target_020910dc();
extern s32 target_02091160();
extern u16 * target_020099ec();
extern u16 target_02088d2c();
extern u16 target_02090efc();
extern u16 target_02090f0c();
extern u16 target_02090f1c();
extern u16 target_02090f2c();
extern u32 target_020b7520;
extern u32 target_020ba9c0;
extern u32 target_020c88a4;
extern u32 target_021a0ad0;
extern u32 target_021a0b70;
extern u32 target_021a0ba8;
extern u32 target_021a2708;
extern void target_02001304();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002ac0();
extern void target_02002b00();
extern void target_02007a08();
extern void target_02008cb4();
extern void target_02008dec();
extern void target_02008e38();
extern void target_02008f1c();
extern void target_020094f0();
extern void target_0200952c();
extern void target_02088df0();
extern void target_02088ff4();
extern void target_020891a4();
extern void target_0208f680();
extern void target_020954f0();
extern void target_02095540();
extern void target_020955c4();
extern void target_020956d8();
extern void target_02095860();
extern void target_020ab4f0();


int main_0200b544_usa_ast(undefined *arg0)
{
  char *pcVar1;
  if ((*(*((char **) arg0))) == '\x1a')
  {
    pcVar1 = (*((char **) arg0) = (*((char **) arg0)) + 1);
    *((char **) arg0) = pcVar1 + (*pcVar1);
    return 1;
  }
  return 0;
}



