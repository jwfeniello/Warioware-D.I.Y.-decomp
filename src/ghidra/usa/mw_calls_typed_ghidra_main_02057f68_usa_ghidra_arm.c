/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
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
extern s32 * target_02057d10();
extern s32 target_02058728();
extern s32 target_02058930();
extern s32 target_02058968();
extern s32 target_02058b78();
extern s32 strncmp();
extern u32 target_020c440c;

int main_02057f68_usa_ghidra(int arg0,int arg1)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = target_02057d10(arg0);
  if (puVar1 == (undefined *)0x0) {
    return 0;
  }
  if (*(int *)(puVar1 + 0x194) == arg1) {
    return 1;
  }
  if (*(int *)(puVar1 + 400) != 0 && *(int *)(puVar1 + 0x194) != arg1) {
    return 0;
  }
  if ((arg1 == 0) && (iVar2 = strncmp(*(int *)(puVar1 + 0x14),((u32)&target_020c440c),8), iVar2 == 0)) {
    return 0;
  }
  *(int *)(puVar1 + 0x194) = arg1;
  if (arg1 == 0) {
    *(undefined4 *)(puVar1 + 400) = 0;
    return 1;
  }
  *(undefined4 *)(puVar1 + 400) = 0;
  *(code **)(puVar1 + 0x1a0) = target_02058728;
  *(code **)(puVar1 + 0x1a4) = target_02058930;
  *(code **)(puVar1 + 0x1a8) = target_02058968;
  *(code **)(puVar1 + 0x1ac) = target_02058b78;
  *(undefined4 *)(puVar1 + 0x198) = 0;
  *(undefined4 *)(puVar1 + 0x19c) = 0;
  return 1;
}

