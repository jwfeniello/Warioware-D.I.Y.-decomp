/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreationButtonPressHandler ov014_021e093c_usa_point_update
#define CopyRecordSlotData target_021e23e4
#define PlaySoundEffect target_02005ba4
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern s32 CopyRecordSlotData();
extern u8 target_021a2c28[];
extern u8 target_021e2c00[];
extern void PlaySoundEffect();
extern void RestartControlAnimation();
extern void ActivateButtonAndPlaySound();
extern void target_021e1f4c();

void CreationButtonPressHandler(undefined *arg0,int arg1)

{
  int iVar1;
  
  ActivateButtonAndPlaySound(arg0,(undefined *)arg1,'\0',1,0);
  CopyRecordSlotData(arg0,*(int *)(arg0 + 0x12964),(*(s32 *)target_021a2c28));
  target_021e1f4c(arg0);
  RestartControlAnimation(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e2c00+0x128));
      point.y = ((*(s32 *)(target_021e2c00+0x12c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  arg0[0x58] = arg0[0x58] | 0x80;
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  PlaySoundEffect(arg0 + 0x120,0x23);
  return;
}
