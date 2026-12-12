/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionToPosition main_0200f190_usa_parameter_types
#define StartWidgetMotionDefault target_0200d75c_a6
#define GetAbsoluteX target_0200eed4_a1
#define GetAbsoluteY target_0200eeec_a1
#define UpdateAnimationTimer target_0200d814_a1
#define SetWidgetPosition target_0200e560_a3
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
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetWidgetPosition_arg0 {
    u8 padding_0[56];
    u16 field_38;
    u16 field_3a;
};
struct Data_GetAbsoluteX_arg0 {
    u8 padding_0[20];
    s16 field_14;
    u8 padding_16[34];
    s16 field_38;
};
struct Data_GetAbsoluteY_arg0 {
    u8 padding_0[22];
    s16 field_16;
    u8 padding_18[34];
    s16 field_3a;
};
struct Data_StartWidgetMotionToPosition_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
extern s16 GetAbsoluteX(struct Data_GetAbsoluteX_arg0 *);
extern s16 GetAbsoluteY(struct Data_GetAbsoluteY_arg0 *);
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetWidgetPosition(struct Data_SetWidgetPosition_arg0 *, s16, s16);

void StartWidgetMotionToPosition(struct Data_StartWidgetMotionToPosition_arg0 *arg0,short arg1,s8 arg2,ushort arg3,ushort arg4,
                  uchar arg5)

{
  short arg1_00;
  short arg2_00;
  
  arg1_00 = GetAbsoluteX((struct Data_GetAbsoluteX_arg0 *)arg0);
  arg2_00 = GetAbsoluteY((struct Data_GetAbsoluteY_arg0 *)arg0);
  arg0->field_14 = 0;
  arg0->field_16 = 0;
  SetWidgetPosition((struct Data_SetWidgetPosition_arg0 *)arg0,arg1_00,arg2_00);
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg0[1].padding_0 + 0xc));
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,0,-1,arg1_00,arg2_00,arg5);
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,arg3,-1,arg1_00,arg2_00,arg5);
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,arg4,-1,arg1,(short)arg2,'\0');
  StartWidgetMotionDefault(arg0[1].padding_0 + 0xc,arg4 + 1,-1,arg1,(short)arg2,'\0');
  return;
}

