/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimatePanelGuideSpriteRight main_020454a4_usa_animation_coordinates
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UploadSpriteFrame target_02045a08
#define UpdateAnimationTimer target_0200d814
#define PushWidgetKeyframes target_0200d91c
#define SetWidgetPosition target_0200e560
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
extern u8 target_020c210c[];
extern void StartWidgetMotionDefault();
extern void UpdateAnimationTimer();
extern void PushWidgetKeyframes();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void UploadSpriteFrame();

undefined4 AnimatePanelGuideSpriteRight(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  byte bVar4;
  
  uVar3 = 0;
  switch(param_2) {
  case 0:
    SetControlVisibility(param_1 + 0x3f0,0);
    uVar3 = 1;
    break;
  case 1:
    SetControlVisibility(param_1 + 0x3f0,1);
    uVar3 = 1;
    break;
  case 2:
    *(undefined4 *)(param_1 + 0x13e8) = 8;
    SetControlVisibility(param_1 + 0x3f0,1);
    *(undefined2 *)(param_1 + 0x404) = 0xa0;
    *(undefined2 *)(param_1 + 0x406) = 0x60;
    SetWidgetPosition(param_1 + 0x3f0,0,0);
    MoveWidgetToAbsolutePositionAlt((void *)(param_1 + 0x3f0),0x80,0x60,(ushort)*(undefined4 *)(param_1 + 0x13e8),
                  '\x04');
    *(byte *)(param_1 + 0x41c) = *(byte *)(param_1 + 0x41c) & ~0x2u;
{volatile u32 *p=(volatile u32 *)target_020c210c;u32 x=p[6], y=p[7];
*(u32 *)(param_1 + 0x4a4)=x;
*(u32 *)(param_1+0x4a8)=y;}
    break;
  case 3:
    *(undefined4 *)(param_1 + 0x13e8) = 8;
    MoveWidgetToAbsolutePositionAlt((void *)(param_1 + 0x3f0),0xa0,0x60,(ushort)*(undefined4 *)(param_1 + 0x13e8),
                  '\x04');
    *(byte *)(param_1 + 0x41c) = *(byte *)(param_1 + 0x41c) & ~0x2u;
{volatile u32 *p=(volatile u32 *)target_020c210c;u32 x=p[8], y=p[9];
*(u32 *)(param_1 + 0x4a4)=x;
*(u32 *)(param_1+0x4a8)=y;}
    break;
  case 4:
    uVar2 = *(byte *)(param_1 + 0x13f7) & 1;
    *(char *)(param_1 + 0x13f7) = (char)uVar2;
    UploadSpriteFrame(param_1,1,uVar2);
    break;
  case 5:
{int value=(*(byte *)(param_1 + 0x13f7) & 1) + 2;*(byte *)(param_1 + 0x13f7)=value;
    UploadSpriteFrame(param_1,1,*(byte *)(param_1 + 0x13f7));
}
    break;
  case 6:
    *(undefined4 *)(param_1 + 0x13e8) = 8;
    UpdateAnimationTimer((void *)(param_1 + 0x414));
    StartWidgetMotionDefault((void *)(param_1 + 0x414),0,-1,0,*(short *)(param_1 + 0x42a),'\x02');
    StartWidgetMotionDefault((void *)(param_1 + 0x414),(ushort)*(undefined4 *)(param_1 + 0x13e8),-1,0,0,'\x04')
    ;
    *(byte *)(param_1 + 0x41c) = *(byte *)(0x41c + param_1) & ~2u;
    break;
  case 7:
    PushWidgetKeyframes((void *)(param_1 + 0x414),2);
  }
  return uVar3;
}
