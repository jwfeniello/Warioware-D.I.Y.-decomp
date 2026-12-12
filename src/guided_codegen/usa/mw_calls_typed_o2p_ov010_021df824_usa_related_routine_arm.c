/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideControlBackward ov010_021df824_usa_related_routine
#define SetControlVisibility target_0200ea20_a2
#define StartWidgetMotionDefault target_0200d75c_a6
#define PlaySoundEffect target_02005ba4_a0
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define UpdateAnimationTimer target_0200d814_a1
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
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov010_021df720_arg0 {
    u8 padding_0[160528];
    u32 field_27310;
    u8 padding_27314[4];
    u32 field_27318;
    u32 field_2731c;
    u32 field_27320;
    u32 field_27324;
};
struct Data_func_ov010_021df720_arg1 {
    u8 padding_0[44];
    u8 field_2c;
};
extern void PlaySoundEffect();
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);

void SlideControlBackward(struct Data_func_ov010_021df720_arg0 *arg0,struct Data_func_ov010_021df720_arg1 *arg1)

{
  uint uVar1;
  
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg1->padding_0 + 0x24));
  StartWidgetMotionDefault(arg1->padding_0 + 0x24,0,0x21,0,0,'\0');
  StartWidgetMotionDefault(arg1->padding_0 + 0x24,8,0x20,0,0,'\0');
  arg1->field_2c = arg1->field_2c & ~0x2u;
  uVar1 = arg0->field_27310 - 1;
  arg0->field_27310 = uVar1;
  if (!((int)uVar1 > 0)) {
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x26f54),0);
    arg0->field_27310 = 0;
  }
  else {
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x26f54),1);
  }
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x270c4),1);
  SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *)(((u8 *)(arg0->padding_0) + 0x26eac)),
                (short)((arg0->field_27310 + 0xa8) * 0x10000 >> 0x10));
  arg0->field_2731c = arg0->field_27318;
  arg0->field_27320 = arg0->field_27310 * -0x100;
  arg0->field_27324 = 0x10;
  PlaySoundEffect(((u8 *)(arg0) + 0x120), 5, ((u8 *)(arg0) + 0x27000), 16);
  return;
}
