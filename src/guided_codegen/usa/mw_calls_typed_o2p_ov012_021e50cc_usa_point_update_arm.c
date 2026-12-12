/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationPromptButton ov012_021e50cc_usa_point_update
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawEditorPromptBackground target_02038ca0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern s8 * GetMessageString();
extern u8 gMessageBank[];
extern u8 target_021ecd00[];
extern void SetAnimationActive();
extern void MoveWidgetToAbsolutePositionAlt();
extern void RestartControlAnimation();
extern void ActivateButtonAndPlaySound();
extern void DrawEditorPromptBackground();

void ShowCreationPromptButton(undefined *arg0,int arg1)

{
  int iVar1;
  undefined *arg2;
  
  ActivateButtonAndPlaySound(arg0,(undefined *)arg1,'\0',1,0);
  MoveWidgetToAbsolutePositionAlt(arg0 + 0xd6f4,0,0,8,'\x04');
  SetAnimationActive(arg0 + 0xd6f4,0);
  arg2 = GetMessageString((undefined *)((u32)gMessageBank),0xa0017);
  DrawEditorPromptBackground(arg0,arg0 + 0x2578,(int)arg2);
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  arg0[0x58] = arg0[0x58] | 0x80;
  RestartControlAnimation(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ecd00+0x160));
      point.y = ((*(s32 *)(target_021ecd00+0x164))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  return;
}
