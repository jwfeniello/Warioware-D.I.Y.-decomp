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

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned short undefined2;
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

