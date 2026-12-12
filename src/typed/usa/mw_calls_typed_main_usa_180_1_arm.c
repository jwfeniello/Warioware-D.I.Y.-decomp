/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveWidgetPositionAndReset main_0200ee98_usa_typed
#define SetControlOffsetY main_0200f53c_usa_typed
#define SetKeyboardOffsetY main_0200f7ac_usa_typed
#define SnapWidgetToAbsolutePosition main_0200ef04_usa_typed
#define StartAnimationSimple main_0200d730_usa_typed
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushAnimationKeyframe target_0200d7bc
#define UpdateWidgetScrollYMotion target_0200f3f0
#define UpdateWidgetScrollYMotionAlt target_0200f6b4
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern short GetAbsoluteX();
extern short GetAbsoluteY();
extern void PushAnimationKeyframe();
extern void UpdateAnimationTimer();
extern void SetWidgetPosition();
extern void UpdateWidgetScrollYMotion();
extern void UpdateWidgetScrollYMotionAlt();

void  SaveWidgetPositionAndReset(void *a1)
{
  short v2; 

  v2 = GetAbsoluteY(a1);
  *((u16 *)a1 + 10) = GetAbsoluteX(a1);
  *((u16 *)a1 + 11) = v2;
  SetWidgetPosition(a1, 0, 0);
  UpdateAnimationTimer((char *)a1 + 36);
}

void  SetControlOffsetY(void *a1, int a2)
{
  UpdateWidgetScrollYMotion(a1, 0, 0, 0, a2);
}

void  SetKeyboardOffsetY(void *a1, int a2)
{
  UpdateWidgetScrollYMotionAlt(a1, 0, 0, 0, a2);
}

void  SnapWidgetToAbsolutePosition(void *a1)
{
  short v2; 
  short v3; 

  v2 = GetAbsoluteX(a1);
  v3 = GetAbsoluteY(a1);
  SetWidgetPosition(a1, v2, v3);
  *((u16 *)a1 + 10) = 0;
  *((u16 *)a1 + 11) = 0;
  UpdateAnimationTimer((char *)a1 + 36);
}

void  StartAnimationSimple(int a1, int a2, int a3)
{
  PushAnimationKeyframe((void *)a1, a2, a3, 0, 0, 0, 1u, -1);
}

