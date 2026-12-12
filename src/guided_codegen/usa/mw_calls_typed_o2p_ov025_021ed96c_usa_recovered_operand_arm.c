/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpriteMotion ov025_021ed96c_usa_recovered_operand
#define _s32_div_f target_020b3f68_a2
#define StartWidgetMotionDefault target_0200d75c_a6
#define ApplySpriteIfEnabled target_02005b84_a2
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
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov025_021ed96c_arg0 {
    u8 padding_0[274168];
    u8 field_42ef8;
    u8 padding_42ef9[8431];
    u32 field_44fe8;
    u8 field_44fec;
};
extern u64 _s32_div_f(s32, s32);
extern u8 target_020c0b70[];
extern void ApplySpriteIfEnabled(s32, s32);
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);

void UpdateSpriteMotion(struct Data_func_ov025_021ed96c_arg0 *arg0)

{
  ulonglong uVar1;
  
  arg0->field_44fe8 = 0;
  arg0->field_44fec = '\0';
  *(u16 *)((u8 *)arg0 + 0x42ee0) = 0;
  *(u16 *)((u8 *)arg0 + 0x42ee2) = 0;
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(((u8 *)(arg0->padding_0) + 0x42ef0)));
  uVar1 = _s32_div_f(0,(*(s32 *)target_020c0b70));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,4,0x78,0x7d,'\0');
  uVar1 = _s32_div_f(0x8e8,(*(s32 *)target_020c0b70));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,4,0x78,0x7d,'\x04');
  uVar1 = _s32_div_f(0x960,(*(s32 *)target_020c0b70));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,5,0x78,0x7d,'\x04');
  uVar1 = _s32_div_f(0x1ba8,(*(s32 *)target_020c0b70));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,5,0x116,0x7d,'\x04');
  arg0->field_42ef8 = arg0->field_42ef8 & ~0x2u;
  ApplySpriteIfEnabled((int)(arg0->padding_0 + 0x411c8),0x1f6);
  return;
}
