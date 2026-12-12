/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionAnimated main_0200f954_usa_lines
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char byte;
typedef int bool;
typedef unsigned int undefined4;
extern void StartWidgetMotion();
extern void UpdateAnimationTimer();

void StartWidgetMotionAnimated(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  UpdateAnimationTimer((void *)(param_1 + 0x24));
  StartWidgetMotion((void *)(param_1 + 0x24),0,-1,0,0,'\0','\x01');
  StartWidgetMotion((void *)(param_1 + 0x24),1,-1,0,0,'\0','\x03');
  StartWidgetMotion((void *)(param_1 + 0x24),8,-1,0,0,'\0','\x02');
  StartWidgetMotion((void *)(param_1 + 0x24),0x10,-1,0,0,'\0','\x02');
  *(byte *)(param_1 + 0x2c) = *(byte *)(param_1 + 0x2c) & ~0x1u | 1;
  return;
}

