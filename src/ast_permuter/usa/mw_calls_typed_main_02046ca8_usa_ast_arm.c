/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneScriptSpriteControl main_02046ca8_usa_ast
#define LoadCanvasCharFile target_01ff863c
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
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
extern s32 LoadCanvasCharFile();
extern s32 LoadTwoResources();
extern u8 target_020c28ac[];
extern u8 target_020c28b8[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void AttachChildToVector_02010eb0();
extern void SetSpriteAnimParams();

void InitSceneScriptSpriteControl(int param_1, int param_2, int param_3, int param_4, short param_5)
{
  short new_var;
  if ((param_2 != 0) && (param_3 != 0))
  {
    SetSpriteAnimParams((void *) (param_1 + 0x150), param_2, param_3, param_4);
    new_var = *((short *) (param_1 + 0x16));
    *((short *) (param_1 + 0x164)) = 0x80 - (*((short *) (param_1 + 0x14)));
    *((short *) (param_1 + 0x166)) = 0x6c - new_var;
    SetSpriteAnimationIndex((void *) (param_1 + 0x218), param_5);
    *((int *) (param_1 + 0x1a8)) = param_1;
    SetControlVisibility(param_1 + 0x150, 0);
  }
  LoadTwoResources((u32) target_020c28ac);
  LoadCanvasCharFile((void *) (param_1 + 0xe8), (u32) target_020c28b8, 0, 0);
  AttachChildToVector_02010eb0(param_1, param_1 + 0x150);
  return;
}



