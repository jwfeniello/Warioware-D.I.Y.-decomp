/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorSelectionList ov019_02203fc4_usa_PositionEditorSelectionList
#define SetControlVisibility target_0200ea20
#define ClampInt_021e93b8 target_021e93b8
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define SetEditorListControlsVisibility target_02034430
#define PositionEditorPanel_02204164 target_02204164
#define IsEditorRuleSet target_02030ad8
#define LoadEditorRowTilesOffset30 target_021f77a8
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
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
#define CountActiveRuleEntries_0202dde8 target_0202dde8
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
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[], target_020bfc00;
void target_021f1b0c(u8 *, int, int, int), ClampInt_021e93b8(int *, int, int),
    LoadEditorPanelTiles_Surface25C8(u8 *, int, int, int, int), LoadEditorListTilemap_021f7bf8(u8 *),
    SetEditorListControlsVisibility(u8 *, int), PositionEditorPanel_02204164(u8 *, MemberCallbackRecord);
int CountActiveRuleEntries_0202dde8(u8 *);
}
extern "C" {
int IsEditorRuleSet(u8 *, int);
void target_021f33e4(u8 *, int, int, int), LoadEditorRowTilesOffset30(u8 *);
}

extern "C" void PositionEditorSelectionList(u8 *s) {
  if (*(int *)(s + 0x2b730) == 64 &&
      !IsEditorRuleSet(*(u8 **)(target_021cad24 + 0xb2c),
                       *(int *)(s + 0x2b76c)))
    return;
  target_021f33e4(s, 18, 21, 0);
  int row = 0;
  if (*(int *)(s + 0x2b730) != 64) {
    row = *(int *)(s + 0x2b7e8) * 3 - 11;
    ClampInt_021e93b8(&row, 0, *(int *)(s + 0x2b860) - 18);
  }
  *(short *)(s + 0x1182a) = -row * 8;
  *(short *)(s + 0x11a72) = -row * 8;
  LoadEditorPanelTiles_Surface25C8(s, 39, 1, row, 18);
  LoadEditorListTilemap_021f7bf8(s);
  if (*(int *)(s + 0x2b730) == 64)
    LoadEditorRowTilesOffset30(s);
  SetEditorListControlsVisibility(s + 0x5ed08, 0);
  SetControlVisibility(s + 62320, 0);
  SetControlVisibility(s + 63464, 0);
  SetControlVisibility(s + 65064, 0);
  SetControlVisibility(s + 69608, 0);
  SetControlVisibility(s + 71664, 1);
  PositionEditorPanel_02204164(s, target_020bfc00);
  MemberCallbackRecord cb = target_0220b5e0[171];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0xec5c) = cb;
  SetControlVisibility(s + 0xec00, 1);
}
