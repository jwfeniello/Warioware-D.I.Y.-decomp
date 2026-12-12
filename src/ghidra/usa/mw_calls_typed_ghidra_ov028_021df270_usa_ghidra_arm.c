/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateProfileSceneControls ov028_021df270_usa_ghidra
#define SetAnimationActive target_0200ee2c
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define IsSceneEnabled target_02039dbc
#define ApplySpriteIfEnabled target_02005b84
#define PlayEntrySoundEffect_021df510 target_021df510
#define DrawRecordSlotPreview target_021df540
#define SetAllListWidgetsEnabled target_021df840
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined;
extern s32 IsSceneEnabled();
extern u8 target_021df954[];
extern void ApplySpriteIfEnabled();
extern void EnableButtonAndRefresh();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void PlayEntrySoundEffect_021df510();
extern void DrawRecordSlotPreview();
extern void SetAllListWidgetsEnabled();

void UpdateProfileSceneControls(undefined *arg0,undefined *arg1)

{
  int iVar1;
  
  PlayEntrySoundEffect_021df510(arg0,arg1,0);
  *(int *)(arg0 + 0x3240) = *(int *)(arg0 + 0x3240) + 1;
  SetControlVisibility(arg0 + 0x2b20,0);
  EnableButtonAndRefresh(arg0 + 0x2b20);
  SetAnimationActive(arg0 + 0x2b20,0);
  SetControlVisibility(arg0 + 0x2520,0);
  EnableButtonAndRefresh(arg0 + 0x2520);
  SetAnimationActive(arg0 + 0x2520,0);
  if (*(int *)(arg0 + 0x3240) < 5) {
    SetAnimationActive(arg0 + 0x2ec8,1);
    DrawRecordSlotPreview(arg0);
    return;
  }
  iVar1 = IsSceneEnabled();
  if (iVar1 != 0) {
    ApplySpriteIfEnabled((int)(arg0 + 0x3264),
                  (uint)*(ushort *)(&(*(u8 *)target_021df954) + *(int *)(arg0 + 0x3260) * 2));
  }
  SetAllListWidgetsEnabled(arg0,1);
  return;
}

