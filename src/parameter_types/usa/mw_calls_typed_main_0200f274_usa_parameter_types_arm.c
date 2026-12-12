/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartControlAnimation main_0200f274_usa_parameter_types
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned short ushort;
typedef int bool;
typedef unsigned int undefined4;
extern void StartWidgetMotionDefault();
extern void UpdateAnimationTimer();

void RestartControlAnimation(int param_1,u8 param_2,undefined4 param_3,undefined4 param_4)

{
  UpdateAnimationTimer((void *)(param_1 + 0x24));
  StartWidgetMotionDefault((void *)(param_1 + 0x24),0,-1,0,0,'\0');
  StartWidgetMotionDefault((void *)(param_1 + 0x24),(ushort)param_2,-1,0,0,'\0');
  return;
}

