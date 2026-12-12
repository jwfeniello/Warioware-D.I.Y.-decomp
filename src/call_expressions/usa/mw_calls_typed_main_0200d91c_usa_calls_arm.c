/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushWidgetKeyframes main_0200d91c_usa_calls
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned char byte;
typedef int bool;
extern void PushAnimationKeyframe();
extern void target_0200d7bc_a8(void *, u16, s16, s16, s16, u8, u8, s16);
extern void UpdateAnimationTimer();

void PushWidgetKeyframes(void *param_1,short param_2)

{
  UpdateAnimationTimer(param_1);
  PushAnimationKeyframe(param_1,0,-1,0,0,'\x04','\x01',-1);
  target_0200d7bc_a8(param_1, 8, -1, 0, -param_2, '\x02', '\x01', -1);
  PushAnimationKeyframe(param_1,0x10,-1,0,0,'\x04','\x01',-1);
  PushAnimationKeyframe(param_1,0x18,-1,0,param_2,'\x02','\x01',-1);
  PushAnimationKeyframe(param_1,0x20,-1,0,0,'\0','\x01',-1);
  *(byte *)((int)param_1 + 8) = *(byte *)((int)param_1 + 8) | 2;
  return;
}

