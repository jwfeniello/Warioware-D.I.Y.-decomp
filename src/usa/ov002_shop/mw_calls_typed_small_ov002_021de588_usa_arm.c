/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneComponents ov002_021de588_usa_call
#define ConstructStagePlate ov002_021dee1c_usa_call
#define DestructStagePlate ov002_021dee4c_usa_call
#define SetRecordFlagBit ov002_021dfe10_usa_body
#define ShowEditorPanel ov002_021e00cc_usa_call
#define HideEditorPanel ov002_021e00f8_usa_call
#define SetSpritePosition_021e194c ov002_021e194c_usa_call
#define SetMenuItemPosition1A ov002_021e1958_usa
#define SelectFourOptionMenuIfChanged ov002_021e1db8_usa_call
#define SelectMenuCategoryIfChanged ov002_021e1df8_usa_call
#define SelectMenuEntryIfChanged ov002_021e22ec_usa_call
#define InitMenuSlotDisplay ov002_021e5440_usa_call
#define UpdateAndResetGlobal_021e54ac ov002_021e54ac_usa_call
#define InitControlAndSetCallback6574 ov002_021e54c8_usa_call
#define UpdateAndResetGlobal_021e556c ov002_021e556c_usa_call
#define InitControlAndSetCallback65B4 ov002_021e5588_usa_call
#define StartMenuTileExitAnimation ov002_021e6364_usa_call
#define ResetMenuOptionState ov002_021e6690_usa_call
#define PlayEntrySoundEffect_021e66b0 ov002_021e66b0_usa_call
#define SetMenuPanelControlsVisibility ov002_021e751c_usa_call
#define SetControlVisibility target_0200ea20
#define ClearBgFlagAndCallbacks target_021e5390
#define FillTilemapRange target_02008e20
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define SetMotionReverse target_0200ee2c
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ReleaseImageBuffer target_01ff8364
#define PlaySoundEffect target_02005ba4
#define ConstructPaletteResource target_02007930
#define DestructPaletteResource target_0200794c
#define FreeDynamicBuffer target_020079c0
#define MoveDisplayObjectToObject target_0200f144
#define ConstructCase target_020406dc
#define DestructCaseBase target_02040a24
#define ReleaseCase target_02040b74
#define OpenMessageWindow target_02043aa0
#define CloseMessageWindow target_02043ad0
#define InitializeMenuSlotDisplay target_021e5b10
#define StartStatRowsDelay target_021e6574
#define StartStageScoresDelay target_021e65b4
#define SelectHomeOption target_021e7ba8
#define SelectBoothOption target_021e7d4c
#define RefreshRankingTabs target_021e832c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ConstructImageBuffer();
extern int DestructImageBuffer();
extern int ReleaseImageBuffer();
extern int PlaySoundEffect();
extern int ConstructPaletteResource();
extern int DestructPaletteResource();
extern int FreeDynamicBuffer();
extern int FillTilemapRange();
extern int PushShownMotionKeyframe();
extern int ClearMotion();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int MoveDisplayObjectToObject();
extern int ConstructCase();
extern int DestructCaseBase();
extern int ReleaseCase();
extern int OpenMessageWindow();
extern int CloseMessageWindow();
extern int ClearBgFlagAndCallbacks();
extern int InitializeMenuSlotDisplay();
extern int StartStatRowsDelay();
extern int StartStageScoresDelay();
extern int target_021e66b0();
extern int SelectHomeOption();
extern int SelectBoothOption();
extern int RefreshRankingTabs();

int  DestroySceneComponents(int a1)
{
  ReleaseCase();
  FreeDynamicBuffer(a1 + 740);
  return ReleaseImageBuffer(a1 + 700);
}

u32 * ConstructStagePlate(u32 *a1)
{
  ConstructCase();
  *a1 = 0x21f00f8u;
  ConstructImageBuffer(a1 + 175);
  ConstructPaletteResource(a1 + 185);
  return a1;
}

int  DestructStagePlate(int a1)
{
  DestructPaletteResource(a1 + 740);
  DestructImageBuffer(a1 + 700);
  DestructCaseBase(a1);
  return a1;
}

int  SetRecordFlagBit(int a1, char a2, int a3)
{
  int result;

  result = a1 + 0x2000;
  *(u32 *)(result + 2860) = *(u32 *)(result + 2860) & ~(1 << a2) | (a3 << a2);
  return result;
}

int  ShowEditorPanel(int a1)
{
  SetMotionReverse(a1 + 96512, 1);
  return CloseMessageWindow(a1 + 9192, 0);
}

int  HideEditorPanel(int a1)
{
  SetMotionReverse(a1 + 96512, 0);
  return OpenMessageWindow(a1 + 9192, 24);
}

void SetSpritePosition_021e194c(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

void SetMenuItemPosition1A(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x1au) = arg1;
    *(volatile u16 *)(arg0 + 0x1cu) = arg2;
}

int  SelectFourOptionMenuIfChanged(int result, int a2)
{
  int v3;
  int v4;

  v3 = *(unsigned char *)(a2 + 188);
  v4 = result;
  if ( *(u32 *)0x21a2bdcu != v3 )
  {
    SelectHomeOption(result, v3, 0);
    return target_021e66b0(v4, a2, 0);
  }
  return result;
}

int  SelectMenuCategoryIfChanged(int result, int a2)
{
  int v3;
  int v4;

  v3 = *(unsigned char *)(a2 + 188);
  v4 = result;
  if ( *(u32 *)0x21a2be0u != v3 )
  {
    SelectBoothOption(result, v3, 0);
    return target_021e66b0(v4, a2, 0);
  }
  return result;
}

int  SelectMenuEntryIfChanged(int result, int a2)
{
  int v3;
  int v4;

  v3 = *(unsigned char *)(a2 + 188);
  v4 = result;
  if ( *(u32 *)0x21a2cc4u != v3 )
  {
    *(u32 *)0x21a2cc4u = v3;
    MoveDisplayObjectToObject(result + 44540, a2, 8, 4);
    RefreshRankingTabs(v4, 0);
    return target_021e66b0(v4, a2, 0);
  }
  return result;
}

int  InitMenuSlotDisplay(int a1, u32 *a2)
{
  ClearBgFlagAndCallbacks(a1, a2);
  return InitializeMenuSlotDisplay(a1);
}

int  UpdateAndResetGlobal_021e54ac(int a1, u32 *a2)
{
  ClearBgFlagAndCallbacks(a1, a2);
  return FillTilemapRange(0x21a0b34u, 0);
}

int  InitControlAndSetCallback6574(int a1, u32 *a2)
{
  ClearBgFlagAndCallbacks(a1, a2);
  return StartStatRowsDelay(a1);
}

int  UpdateAndResetGlobal_021e556c(int a1, u32 *a2)
{
  ClearBgFlagAndCallbacks(a1, a2);
  return FillTilemapRange(0x21a0b34u, 0);
}

int  InitControlAndSetCallback65B4(int a1, u32 *a2)
{
  ClearBgFlagAndCallbacks(a1, a2);
  return StartStageScoresDelay(a1);
}

int  StartMenuTileExitAnimation(int a1, int a2)
{
  SetControlVisibility(a2, 1);
  ClearMotion(a2 + 36);
  PushShownMotionKeyframe(a2 + 36, 0, -1, 0, 0, 10);
  return PushShownMotionKeyframe(a2 + 36, 60, -1, 0, 192, 0);
}

int  ResetMenuOptionState(int a1, int a2)
{
  ClearMotion(a2 + 36);
  *(u16 *)(a2 + 56) = 0;
  *(u16 *)(a2 + 58) = 0;
  return 0;
}

int  PlayEntrySoundEffect_021e66b0(int result, int a2, short a3)
{
  int v3;

  v3 = *(short *)(*(u32 *)(a2 + 4) + 20);
  if ( v3 != -1 )
    return PlaySoundEffect(result + 288, (short)(v3 + a3));
  return result;
}

int  SetMenuPanelControlsVisibility(int a1)
{
  SetControlVisibility(a1 + 10076, 0);
  SetControlVisibility(a1 + 16012, 0);
  SetControlVisibility(a1 + 19540, 0);
  SetControlVisibility(a1 + 25644, 0);
  SetControlVisibility(a1 + 26964, 0);
  SetControlVisibility(a1 + 27548, 0);
  SetControlVisibility(a1 + 36964, 0);
  SetControlVisibility(a1 + 44908, 0);
  SetControlVisibility(a1 + 62788, 0);
  SetControlVisibility(a1 + 65212, 0);
  SetControlVisibility(a1 + 66164, 0);
  SetControlVisibility(a1 + 67116, 0);
  SetControlVisibility(a1 + 68068, 0);
  SetControlVisibility(a1 + 69756, 0);
  SetControlVisibility(a1 + 90544, 0);
  SetControlVisibility(a1 + 15812, 0);
  SetControlVisibility(a1 + 75860, 0);
  SetControlVisibility(a1 + 94440, 0);
  SetControlVisibility(a1 + 98600, 0);
  return SetControlVisibility(a1 + 140772, 0);
}
