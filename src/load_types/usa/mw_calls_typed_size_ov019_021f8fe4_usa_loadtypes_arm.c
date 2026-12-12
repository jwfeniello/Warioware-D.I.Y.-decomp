/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDescriptionBalloon ov019_021f8fe4_usa_loadtypes
#define SetControlVisibility target_0200ea20_a2
#define SetEntryAnimation target_02011960_a3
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
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov019_021f8fe4_arg0 {
    u8 padding_0[71900];
    u16 field_118dc;
    u16 field_118de;
    u8 padding_118e0[220];
    u32 field_119bc;
    u8 padding_119c0[580];
    u32 field_11c04;
};
extern u8 target_022089d0[];
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void ShowDescriptionBalloon(struct Data_func_ov019_021f8fe4_arg0 *arg0,short arg1,short arg2,int arg3)

{
  s32 uVar1;
  
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x118c8),1);
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_0 + 0x118c8),0,arg3);
  uVar1 = arg1 + (*(int *)(&(*(u8 *)target_022089d0) + arg3 * 4) / 2);
  arg0->field_118dc = uVar1;
  arg0->field_118de = arg2;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_119c0 + 0x150),1);
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_119c0 + 0x150),0,arg3);
  *(ushort *)(arg0->padding_119c0 + 0x164) = uVar1;
  *(short *)(arg0->padding_119c0 + 0x166) = arg2 + -0xc0;
  arg0->field_119bc = 0;
  arg0->field_11c04 = 0;
  return;
}

