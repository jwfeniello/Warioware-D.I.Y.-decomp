/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimatePanelGuideSpriteLeft main_02045294_usa_animation_case
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UploadSpriteFrame target_02045a08
#define UpdateAnimationTimer target_0200d814
#define PushWidgetKeyframes target_0200d91c
#define SetWidgetPosition target_0200e560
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
extern u8 target_020c210c[];
extern void StartWidgetMotionDefault();
extern void UpdateAnimationTimer();
extern void PushWidgetKeyframes();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void UploadSpriteFrame();

undefined4 AnimatePanelGuideSpriteLeft(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  byte bVar4;
  
  uVar3 = 0;
  switch(param_2) {
  case 0:
    SetControlVisibility(param_1 + 0x280,0);
    uVar3 = 1;
    break;
  case 1:
    SetControlVisibility(param_1 + 0x280,1);
    uVar3 = 1;
    break;
  case 2:
    *(undefined4 *)(param_1 + 0x13e8) = 8;
    SetControlVisibility(param_1 + 0x280,1);
    *(undefined2 *)(param_1 + 0x294) = 0x60;
    *(undefined2 *)(param_1 + 0x296) = 0x60;
    SetWidgetPosition(param_1 + 0x280,0,0);
    MoveWidgetToAbsolutePositionAlt((void *)(0x280 + param_1),0x80,0x60,(ushort)*(undefined4 *)(param_1 + 0x13e8),
                  '\x04');
    *(byte *)(param_1 + 0x2ac) = *(byte *)(param_1 + 0x2ac) & ~0x2u;
{struct Pair {u32 x,y;};
*(struct Pair *)&(*(undefined4 *)(param_1 + 0x334)) = *(const struct Pair *)&((*(u32 *)target_020c210c));
}
    break;
  case 3:
    *(undefined4 *)(param_1 + 0x13e8) = 8;
    MoveWidgetToAbsolutePositionAlt((void *)(param_1 + 0x280),0x60,0x60,(ushort)*(undefined4 *)(param_1 + 0x13e8),
                  '\x04');
    *(byte *)(param_1 + 0x2ac) = *(byte *)(param_1 + 0x2ac) & ~0x2u;
{struct Pair {u32 x,y;};
*(struct Pair *)&(*(undefined4 *)(param_1 + 0x334)) = *(const struct Pair *)&((*(u32 *)(target_020c210c+0x10)));
}
    break;
  case 4:
    uVar2 = *(byte *)(param_1 + 0x13f6) & 1;
    *(char *)(param_1 + 0x13f6) = (char)uVar2;
    UploadSpriteFrame(param_1,0,uVar2);
    break;
  case 5:
{int value=(*(byte *)(param_1 + 0x13f6) & 1) + 2;*(byte *)(param_1 + 0x13f6)=value;
    UploadSpriteFrame(param_1,0,*(byte *)(param_1 + 0x13f6));
}
    break;
  case 6:
    *(undefined4 *)(param_1 + 0x13e8) = 8;
    UpdateAnimationTimer((void *)(param_1 + 0x2a4));
    StartWidgetMotionDefault((void *)(param_1 + 0x2a4),0,-1,0,*(short *)(param_1 + 0x2ba),'\x02');
    StartWidgetMotionDefault((void *)(param_1 + 0x2a4),(ushort)*(undefined4 *)(param_1 + 0x13e8),-1,0,0,'\x04')
    ;
    *(byte *)(param_1 + 0x2ac) = *(byte *)(param_1 + 0x2ac) & ~2u;
    break;
  case 7:
    PushWidgetKeyframes((void *)(param_1 + 0x2a4),2);
  }
  return uVar3;
}
