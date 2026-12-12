/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_02229bf0 ov030_02229bf0_usa_RecoveredRoutine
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
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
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
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_func_ov030_02242408_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov030_02242630_arg0 {
    u8 padding_0[8];
    u32 field_8;
    u8 field_c;
};
extern s32 target_02242408_a2(struct Data_func_ov030_02242408_arg0 *, s32);
extern u8 target_0224e570[];
extern u8 target_0224e58c[];
extern u8 target_02255668[];
extern void target_02229838_a1(s32);
extern void target_02242630_a3(struct Data_func_ov030_02242630_arg0 *, s32, s32);
extern void target_02242718_a3(s32, s32, void *);
extern void target_02244c28_a2(s32, void *);


void RecoveredRoutine_02229bf0(int arg0)

{
  byte bVar1;
  byte bVar2;
  void *arg2;
  int iVar3;
  
  *(short *)((*(s32 *)target_02255668) + 0x14) = *(u16 *)((*(s32 *)target_02255668) + 0x14) + 1;
  if (*(ushort *)((*(s32 *)target_02255668) + 0x14) < 0x10) {
    return;
  }
  bVar1 = (&(*(u8 *)target_0224e58c))[*(byte *)((*(s32 *)target_02255668) + 0x17)];
  iVar3 = 0;
  if (bVar1 != 0) {
    do {
      bVar2 = (&(*(u8 *)target_0224e570))[iVar3 + (uint)*(byte *)((*(s32 *)target_02255668) + 0x17) * 2];
      u32 call_value_19_1 = (u32)((uint)bVar2);
      arg2 = (void *)target_02242408_a2(*(struct Data_func_ov030_02242408_arg0 **)
                                          ((*(s32 *)target_02255668) + iVar3 * 4),0);
      target_02242718_a3(0, call_value_19_1, arg2);
      target_02242630_a3(*(struct Data_func_ov030_02242630_arg0 **)((*(s32 *)target_02255668) + iVar3 * 4),-1,1);
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)(uint)bVar1);
  }
  target_02229838_a1(0xa8);
  *(undefined2 *)((*(s32 *)target_02255668) + 0x14) = 0;
  *(undefined1 *)((*(s32 *)target_02255668) + 0x16) = 0xff;
  if (*(int *)((*(s32 *)target_02255668) + 0x10) == 0) {
    return;
  }
  *(undefined4 *)((*(s32 *)target_02255668) + 0x10) = 0;
  target_02244c28_a2(0,(void *)arg0);
  return;
}
