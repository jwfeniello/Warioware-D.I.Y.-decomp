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
extern s32 target_021e5358();
extern s32 target_021f2f5c();
extern s32 target_021f3114();
extern s32 target_02202b3c();

void ov005_021f2fa0_eur_packed(int param_1,int param_2)

{
    struct PackedBits7_1 { unsigned char : 7; unsigned char value : 1; };
  int iVar1;
  
  iVar1 = target_021f2f5c();
  *(int *)(param_1 + 0x25e0) = *(int *)(param_1 + 0x25e0) + param_2;
  target_021f3114(param_1 + 0x25e0,0,iVar1 + -1);
  if (*(int *)(param_1 + 0x25e0) == 0) {
    target_02202b3c(param_1,0x15,0,1);
    target_02202b3c(param_1,0xf,1,0);
    target_02202b3c(param_1,0x14,1,0);
    target_02202b3c(param_1,0x16,0,0);
  }
  else if (*(int *)(param_1 + 0x25e0) == iVar1 + -1) {
    target_02202b3c(param_1,0x15,1,0);
    target_02202b3c(param_1,0xf,0,0);
    target_02202b3c(param_1,0x14,0,1);
    target_02202b3c(param_1,0x16,1,0);
  }
  else {
    target_02202b3c(param_1,0x15,1,0);
    target_02202b3c(param_1,0xf,0,0);
    target_02202b3c(param_1,0x14,1,0);
    target_02202b3c(param_1,0x16,0,0);
  }
  target_021e5358(param_1,0x7009e,*(int *)(param_1 + 0x25e0) + 0x7009b,iVar1);
  ((struct PackedBits7_1 *)&(*(byte *)(param_1 + 0x264c)))->value = 0;
  return;
}

