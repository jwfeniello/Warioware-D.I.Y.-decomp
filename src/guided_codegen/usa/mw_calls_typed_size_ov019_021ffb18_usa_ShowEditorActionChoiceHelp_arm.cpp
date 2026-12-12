/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorActionChoiceHelp ov019_021ffb18_usa_ShowEditorActionChoiceHelp
#define DrawSceneMessage_021f884c target_021f884c
#define FillTilemapSequence target_02009770
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorCursorWidget target_02203568
#define SetAnimationActive target_0200ee2c
#define SeekControlAnimationToEnd target_0200e360
#define LoadEditorBackgrounds target_021f168c
#define ApplySpriteIfEnabled target_02005b84
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorToolbarTilesTop target_021f72fc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshObjectAnimationSlotPreviews target_021f8e24
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define RefreshEditorRangeControls target_021fb614
#define PositionEditorList target_02203818
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define LoadEditorFrameTilemap target_021f80b0
#define GetMessageString target_0200c3cc
#define SetEditorControlByIndex target_02206510
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define ActivateEditorPanel_02203d00 target_02203d00
#define RefreshEditorActionFocus target_021ff8c8
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int ReadRuleBits(u8 *, int, int), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(u8 *, int, int), GetAbsoluteX(u8 *),
    IsObjectRuleSlotUsed(u8 *, int, int), IsSceneEnabled();
void SetEditorInputMode1(u8 *), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *), ShowSlidingEditorControl_02203498(u8 *, u8 *, int, int),
    ShowEditorCursorWidget(u8 *), SetAnimationActive(u8 *, int), SeekControlAnimationToEnd(u8 *),
    LoadEditorBackgrounds(u8 *, int), ApplySpriteIfEnabled(u8 *, int),
    DrawMenuRowMessages_021f6a54(u8 *), LoadEditorToolbarTilesTop(u8 *), LoadEditorRowTilesNext(u8 *),
    LoadEditorModePanelTilemapA(u8 *), RefreshObjectSlotEditButtons(u8 *), RefreshObjectAnimationSlotPreviews(u8 *);
}
struct Flags {
  unsigned char low : 7, active : 1;
};
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
void ShowSlidingEditorControl_022032e4(u8 *, u8 *, int, int), RefreshEditorRangeControls(u8 *),
    PositionEditorList(u8 *), DrawEditorPromptBackground(u8 *, u8 *, int),
    ResetEditorPanelControlVisibility(u8 *), LoadEditorFrameTilemap(u8 *);
int GetMessageString(u8 *, int), SetEditorControlByIndex(u8 *, int, int, int);
}
extern "C" {
int GetObjectAnimationByte15(u8 *, int, int);
void ActivateEditorPanel_02203dd0(u8 *), DrawObjectAnimationName(u8 *, int, int),
    DrawMenuLabels_021f6f14(u8 *), LoadEditorOptionTilemap_021f80f8(u8 *), RefreshAnimationFrameControls(u8 *);
}
struct OptionFlag {
  unsigned char set : 1;
};
extern "C" {
void ActivateEditorPanel_02203ea0(u8 *), ActivateEditorPanel_02203d00(u8 *), RefreshEditorActionFocus(u8 *);
int CountActiveMicrogameObjects(u8 *);
}
extern "C" {
extern u8 target_021a0b0c[];
void DrawSceneMessage_021f884c(u8 *, int, int),
    FillTilemapSequence(u8 *, int, int, int, int, int);
}

extern "C" void ShowEditorActionChoiceHelp(u8 *s, int n) {
  int highlighted = n == 4;
  switch ((*(int *)(s + 177968))) {
  case 5:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376468, highlighted);
    break;
  case 6:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376464, highlighted);
    break;
  case 7:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376466, highlighted);
    break;
  case 15:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376456, highlighted);
    break;
  case 16:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376454, highlighted);
    break;
  case 18:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376440, highlighted);
    break;
  case 19:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376436, highlighted);
    break;
  case 20:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376438, highlighted);
    break;
  case 24:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376448, highlighted);
    break;
  case 25:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376434, highlighted);
    break;
  case 32:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376338, highlighted);
    break;
  case 33:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376336, highlighted);
    break;
  case 37:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376333, highlighted);
    break;
  case 41:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376331, highlighted);
    break;
  case 42:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376327, highlighted);
    break;
  case 43:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376329, highlighted);
    break;
  case 50:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376346, highlighted);
    break;
  case 56:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376426, highlighted);
    break;
  case 57:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376319, highlighted);
    break;
  case 67:
    DrawSceneMessage_021f884c(s, (*(int *)(s + 178192)) + 1376470, highlighted);
    break;
  }
  FillTilemapSequence(target_021a0b0c, 4, highlighted ? 17 : 15, 0xd231, 24, 6);
}
