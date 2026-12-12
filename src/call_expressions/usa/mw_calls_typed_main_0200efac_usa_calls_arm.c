/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveWidgetToAbsolutePosition main_0200efac_usa_calls
#define StartWidgetMotionDefault target_0200d75c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define UpdateAnimationTimer target_0200d814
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
extern s16 GetAbsoluteX();
extern s16 GetAbsoluteY();
extern void StartWidgetMotionDefault();
extern void UpdateAnimationTimer();
extern void SetWidgetPosition();

void MoveWidgetToAbsolutePosition(undefined *arg0,int arg1,int arg2,ushort arg3,uchar arg4)

{
  int arg3_00;
  int arg4_00;
  short sVar1;
  short arg1_00;
  short arg2_00;
  
  arg1_00 = GetAbsoluteX(arg0);
  arg2_00 = GetAbsoluteY(arg0);
  arg3_00 = (arg1_00 + arg1) * 0x10000 >> 0x10;
  arg4_00 = (arg2_00 + arg2) * 0x10000 >> 0x10;
  *(undefined2 *)(arg0 + 0x14) = 0;
  *(undefined2 *)(arg0 + 0x16) = 0;
  SetWidgetPosition(arg0,arg1_00,arg2_00);
  UpdateAnimationTimer(arg0 + 0x24);
  sVar1 = (short)arg0;
  StartWidgetMotionDefault(arg0 + 0x24, 0U, -1, (int)arg1_00, (int)arg2_00, (s32) arg4);
  StartWidgetMotionDefault(arg0 + 0x24, arg3, -1, arg3_00, arg4_00, 0);
  StartWidgetMotionDefault(arg0 + 0x24, (u16) (arg3 + 1), -1, arg3_00, arg4_00, 0);
  return;
}

