/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuEntryAnimationState ov002_021eb1ec_usa_call
#define SetMenuMessageTextIfReady ov002_021eb284_usa_call
#define GetThemeStageIndex ov002_021ec6dc_usa_body
#define SetBgLayersVisibility_021ecc44 ov002_021ecc44_usa_call
#define ResetEditorPositionState ov002_021ed010_usa_body
#define ApplySceneSettingByte_021ed038 ov002_021ed038_usa_call
#define ApplySceneSettingByteAlt ov002_021ed064_usa_call
#define InitEditorDefaultState ov002_021ed180_usa_call
#define DeleteMenuScenePanel ov002_021ed1ac_usa_call
#define ResetMenuSoundState target_02005f8c
#define JumpObjectMotionToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define DestructImageBuffer target_01ff81fc
#define ReplaceSceneMode target_02002288
#define RequestSceneMode target_02002298
#define OperatorDelete_02002878 target_02002878
#define DestructPaletteResource target_0200794c
#define GetMessageString target_0200c3cc
#define SetMotionReverse target_0200ee2c
#define IsTutorialScriptDone target_02034e88
#define DestructCaseBase target_02040a24
#define SetMessageWindowText target_02043ae4
#define SetUpViewControls target_021e7088
#define RankShopSales target_021eb5e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructImageBuffer();
extern int ReplaceSceneMode();
extern int RequestSceneMode();
extern int OperatorDelete_02002878();
extern int ResetMenuSoundState();
extern int DestructPaletteResource();
extern int GetMessageString();
extern int JumpObjectMotionToEnd();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int SetEntryAnimation();
extern int IsTutorialScriptDone();
extern int DestructCaseBase();
extern int SetMessageWindowText();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int SetUpViewControls();
extern int RankShopSales();

int  SetMenuEntryAnimationState(int a1, int a2, int a3)
{
  int result;

  SetControlVisibility(a1 + 97464, 1);
  SetEntryAnimation(a1 + 97464, 0, *(u32 *)0x21a2bdcu);
  SetControlVisibility(a1 + 25276, 1);
  SetMotionReverse(a1 + 25276, a2);
  result = SetEntryAnimation(a1 + 25276, 0, *(u32 *)0x21a2bdcu);
  if ( a3 != 0 )
  {
    JumpObjectMotionToEnd(a1 + 97464);
    return JumpObjectMotionToEnd(a1 + 25276);
  }
  return result;
}

int  SetMenuMessageTextIfReady(int a1, int a2)
{
  int result;
  int v5;

  result = IsTutorialScriptDone(0x21cc990u);
  if ( result != 0 )
  {
    v5 = GetMessageString(0x21a2760u, a2);
    return SetMessageWindowText(a1 + 9192, v5);
  }
  return result;
}

int  GetThemeStageIndex(int a1, int a2)
{
  int result;

  result = a2 - 9;
  if ( a2 - 9 < 0 || result >= 5 )
    return -1;
  return result;
}

int  SetBgLayersVisibility_021ecc44(int a1, int a2)
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, a2);
  return NNS_SndPlayerStopSeqByPlayerNo(15, a2);
}

u32 ResetEditorPositionState(u32 arg0)
{
    *(volatile u32 *)((arg0 + 0x22000u) + 0x154u) = 0x30u;
    u32 v1 = *(volatile u32 *)0x20bfc00u;
    u32 v2 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x22000u) + 0x140u) = v1;
    *(volatile u32 *)((arg0 + 0x22000u) + 0x144u) = v2;
    return (arg0 + 0x22000u);
}

int  ApplySceneSettingByte_021ed038(int a1, int a2)
{
  ResetMenuSoundState(0x20ca010u, 16);
  return RequestSceneMode(*(u32 *)(a1 + 16), *(unsigned char *)(a2 + 188));
}

int  ApplySceneSettingByteAlt(int a1, int a2)
{
  ResetMenuSoundState(0x20ca010u, 16);
  return ReplaceSceneMode(*(u32 *)(a1 + 16), *(unsigned char *)(a2 + 188));
}

int  InitEditorDefaultState(int a1)
{
  SetUpViewControls(a1, *(u32 *)0x20c0b64u);
  return RankShopSales(a1, 0, 0);
}

int  DeleteMenuScenePanel(int a1)
{
  DestructPaletteResource(a1 + 740);
  DestructImageBuffer(a1 + 700);
  DestructCaseBase(a1);
  OperatorDelete_02002878(a1);
  return a1;
}
