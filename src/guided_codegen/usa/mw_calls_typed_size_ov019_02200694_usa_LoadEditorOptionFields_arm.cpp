/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorOptionFields ov019_02200694_usa_LoadEditorOptionFields
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define GetMessageString target_0200c3cc
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define SetControlVisibility target_0200ea20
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
#define PositionEditorList target_02203818
#define LoadEditorFrameTilemap target_021f80b0
#define SetEditorControlByIndex target_02206510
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

extern "C" void LoadEditorOptionFields(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    (*(int *)(s + 178168)) = 2;
    (*(int *)(s + 178172)) =
        GetObjectAnimationByte15(*(u8 **)(target_021cad24 + 0xb2c),
                        (*(int *)(s + 178024)), (*(int *)(s + 178164)));
  } else {
    (*(int *)(s + 178200)) = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 8), 0,
        3);
    (*(int *)(s + 178168)) = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 20, 8), 0,
        2);
    (*(int *)(s + 178172)) = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 28, 8), 0,
        4);
  }
  (*(int *)(s + 178196)) = (*(int *)(s + 178024));
  if (ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          1) == 1)
    (*(int *)(s + 178200)) = (*(int *)(s + 178164));
  s[0x58] |= 128;
  ShowSlidingEditorControl_022032e4(s, s + 0x1b518, refresh, 1);
  MoveControlToControl(s + 0x1c170, s + 0x1b5f0 + (*(int *)(s + 178168)) * 368);
  MoveControlToControl(s + 0x1c2e0,
                  s + 0x1b5f0 + ((*(int *)(s + 178172)) + 3) * 368);
  if (!((OptionFlag *)(s + 0xec2c))->set) {
    *(short *)(s + 0x2b82e) = 180;
    *(short *)(s + 0x2b830) = -19;
    ActivateEditorPanel_02203dd0(s);
  }
  DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 0x14008f));
  ResetEditorPanelControlVisibility(s);
  DrawObjectAnimationName(s, (*(int *)(s + 178196)), (*(int *)(s + 178200)));
  DrawMenuLabels_021f6f14(s);
  LoadEditorOptionTilemap_021f80f8(s);
  RefreshAnimationFrameControls(s);
}
