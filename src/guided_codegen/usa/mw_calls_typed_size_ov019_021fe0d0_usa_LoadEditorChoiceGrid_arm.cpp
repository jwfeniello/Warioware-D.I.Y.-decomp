/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorChoiceGrid ov019_021fe0d0_usa_LoadEditorChoiceGrid
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define DrawEditorPromptBackground target_02038ca0
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define PositionEditorList target_02203818
#define ResetEditorPanelControlVisibility target_021fc9c0
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define CountActiveMicrogameObjects target_020313b4
#define GetEditorToolbarOffset target_02203634
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetAnimationCallback target_0200ee5c
#define NNS_SndPlayerSetVolume target_0208c368
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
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
#define RefreshEditorRangeControls target_021fb614
#define LoadEditorFrameTilemap target_021f80b0
#define SetEditorControlByIndex target_02206510
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
#define ActivateEditorPanel_02203d00 target_02203d00
#define RefreshEditorActionFocus target_021ff8c8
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
#include "src/guided_codegen/usa/member_callback.h"
struct ByteFlags {
  unsigned char low : 7, high : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
int GetEditorToolbarOffset(u8 *);
void MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord), target_021fe774(u8 *),
    NNS_SndPlayerSetVolume(u8 *, int);
}

extern "C" void LoadEditorChoiceGrid(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    (*(int *)(s + 178188)) = 0;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 14:
      (*(int *)(s + 178188)) =
          ClampUnsigned_021e389c(
              ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 0, 4),
              0, 6) -
          1;
      break;
    case 27:
      (*(int *)(s + 178188)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 8), 0,
          5);
      break;
    case 30:
      (*(int *)(s + 178188)) =
          ClampUnsigned_021e389c(
              ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 0, 4),
              0, 7) -
          1;
      break;
    case 31:
      (*(int *)(s + 178188)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 4), 0,
          5);
      break;
    case 49:
      (*(int *)(s + 178188)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0,
          3);
      break;
    case 60:
      (*(int *)(s + 178188)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          7);
      break;
    case 61:
      (*(int *)(s + 178188)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 8), 0,
          7);
      break;
    case 62:
      (*(int *)(s + 178188)) = ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          3);
      break;
    }
    if ((*(int *)(s + 178188)) == -1)
      (*(int *)(s + 178188)) = 0;
  }
  *(short *)(s + 0x2b82e) = 96;
  *(short *)(s + 0x2b830) = 64;
  int count = 0;
  switch ((*(int *)(s + 177968))) {
  case 14:
    count = 6;
    break;
  case 27:
    count = 6;
    break;
  case 30:
    count = 6;
    break;
  case 31:
    count = 6;
    break;
  case 49:
    count = 4;
    break;
  case 60:
    count = 8;
    break;
  case 61:
    count = 8;
    break;
  case 62:
    count = 4;
    break;
  }
  for (int i = 0; i < 10; i++) {
    u8 *b = s + 0x16898 + i * 368;
    ((ByteFlags *)(b + 32))->high = i >= count;
    SetControlVisibility(b, i < count);
  }
  MoveControlToControl(s + 0x176f8, s + 0x16898 + (*(int *)(s + 178188)) * 368);
  ShowSlidingEditorControl_022032e4(s, s + 0x167c0, refresh, 1);
  if ((*(int *)(s + 177968)) == 31) {
    unsigned char active =
        CountActiveMicrogameObjects(*(u8 **)(target_021cad24 + 0xb2c)) <= 1;
    ((ByteFlags *)(s + 0x16d08))->high = active;
    ((ByteFlags *)(s + 0x16fe8))->high = active;
  }
  MoveWidgetToAbsolutePositionAlt(s + 0xd8d0, 256, GetEditorToolbarOffset(s), 8, 4);
  SetAnimationCallback(s + 0xd8d0, 0, target_020bfc00);
  switch ((*(int *)(s + 177968))) {
  case 14:
  case 27:
  case 30:
  case 60:
  case 61:
  case 62:
    PositionEditorList(s);
    break;
  case 31:
  case 49:
    ActivateEditorPanel_02203ea0(s);
    break;
  }
  switch ((*(int *)(s + 177968))) {
  case 14:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310857));
    break;
  case 27:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310849));
    break;
  case 30:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310840));
    break;
  case 31:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310832));
    break;
  case 49:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310836));
    break;
  case 60:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310837));
    break;
  case 61:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310838));
    break;
  case 62:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310812));
    break;
  }
  ResetEditorPanelControlVisibility(s);
  target_021fe774(s);
  if ((*(int *)(s + 177968)) == 61)
    NNS_SndPlayerSetVolume(s + 0x29e8, 64);
}
