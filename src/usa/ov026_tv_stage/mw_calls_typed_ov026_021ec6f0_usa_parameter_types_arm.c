/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTimelineControl ov026_021ec6f0_usa_parameter_types
#define gPlayTempo target_020c0b70
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern u8 gPlayTempo[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void SetControlPositionAndRefresh();
extern void MoveWidgetToAbsolutePositionAlt();

void UpdateSceneTimelineControl(undefined *arg0,s16 arg1)

{
  int iVar1;
  
  SetSpriteAnimationIndex(arg0 + 0x43acc,(short)arg1);
  SetControlPositionAndRefresh(arg0 + 0x43a04,0x180,0x60);
  SetControlVisibility(arg0 + 0x43a04,1);
  iVar1 = ((s32)(0xb40) / (s32)((*(s32 *)gPlayTempo)));
  MoveWidgetToAbsolutePositionAlt(arg0 + 0x43a04,0x80,0x60,(ushort)iVar1,'\x04');
  *(undefined4 *)(arg0 + 0x43e60) = 1;
  return;
}

