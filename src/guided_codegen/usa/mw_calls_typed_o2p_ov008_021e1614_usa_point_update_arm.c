/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleButtonRestartAnimation ov008_021e1614_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 target_021e5540[];
extern void SetAnimationActive();
extern void RestartControlAnimation();
extern void ActivateButtonAndPlaySound();

void HandleButtonRestartAnimation(undefined *arg0,undefined *arg1)

{
  int iVar1;
  
  ActivateButtonAndPlaySound(arg0,arg1,'\0',1,0);
  SetAnimationActive(arg0 + 0x237ec,0);
  SetAnimationActive(arg0 + 0x23dac,0);
  SetAnimationActive(arg0 + 0x23f1c,0);
  SetAnimationActive(arg0 + 0x2492c,1);
  SetAnimationActive(arg0 + 0x247bc,1);
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  arg0[0x58] = arg0[0x58] | 0x80;
  RestartControlAnimation(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e5540+0x100));
      point.y = ((*(s32 *)(target_021e5540+0x104))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  return;
}
