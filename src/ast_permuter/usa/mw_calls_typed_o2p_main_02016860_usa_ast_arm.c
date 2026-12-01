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
extern M2C_UNK * target_020113c4();
extern M2C_UNK ** target_02011b80();
extern s32 target_01ff8a38();
extern s32 target_02005b70();
extern s32 target_0200cd04();
extern s32 target_02012d9c();
extern s32 target_02016d7c();
extern s32 target_02016e48();
extern s32 target_02016ef8();
extern s32 target_020a7c54();
extern s32 target_020b6384();
extern u32 target_0200fef8();
extern u32 target_0200ffa0();
extern u32 target_020b755c;
extern u32 target_020b755d;
extern u32 target_020ba9c0;
extern u32 target_020ba9c2;
extern u32 target_020c0544;
extern u32 target_020c0594;
extern u32 target_020c07b4;
extern u32 target_020c085c;
extern void * target_0201168c();
extern void ** target_02001dd4();
extern void *** target_0200fff4();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002878();
extern void target_020086d8();
extern void target_0200e560();
extern void target_0200ffb8();
extern void target_02010008();
extern void target_02010028();
extern void target_02010c90();
extern void target_020112ec();
extern void target_0201139c();
extern void target_0201147c();
extern void target_020118bc();
extern void target_02011c68();
extern void target_02011cc8();
extern void target_02012dc8();
extern void target_02012e3c();
extern void target_0201321c();
extern void target_02013320();
extern void target_02095568();
extern void target_020955c4();


void main_02016860_usa_ast(undefined *arg0, int arg1, int arg2)
{
  int iVar1;
  int iVar2;
  iVar1 = *((int *) arg0);
  iVar2 = 0;
  if (iVar1 != 0)
  {
    iVar2 = *((int *) (iVar1 + 4));
  }
  if ((iVar1 != 0) && ((*((int *) (iVar1 + 4))) != 0))
  {
    if (((*((uint *) (arg0 + 4))) & 0x30) == 0x30)
    {
      iVar2 = target_02016e48(arg0);
      iVar1 = target_02016ef8(arg0);
      target_020086d8(((*((uint *) (arg0 + 4))) & 0xffffffcf) | 0x10, *((int *) ((*((int *) arg0)) + 4)), iVar2, *((int *) ((*((int *) arg0)) + 8)));
      target_020086d8(((*((uint *) (arg0 + 4))) & 0xffffffcf) | 0x20, *((int *) ((*((int *) arg0)) + 4)), iVar1, *((int *) ((*((int *) arg0)) + 8)));
      return;
    }
    iVar2 = target_02016d7c(arg0, (*((uint *) (arg0 + 4))) & 0x30, arg2);
    target_020086d8(*((int *) (arg0 + 4)), *((int *) ((*((int *) arg0)) + 4)), iVar2, *((int *) ((*((int *) arg0)) + 8)));
    return;
  }
  return;
}



