/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorCoordinateControls ov019_0220197c_usa_RefreshEditorCoordinateControls
#define ReadSignedRuleBits target_0202d6f8
#define SetEditorControlByIndex target_02206510
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define SeekControlAnimationToEnd target_0200e360
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define RefreshEditorRangeControls target_021fb614
#define PositionEditorList target_02203818
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define LoadEditorFrameTilemap target_021f80b0
#define GetMessageString target_0200c3cc
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorCursorWidget target_02203568
#define SetAnimationActive target_0200ee2c
#define LoadEditorBackgrounds target_021f168c
#define ApplySpriteIfEnabled target_02005b84
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorToolbarTilesTop target_021f72fc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshObjectAnimationSlotPreviews target_021f8e24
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
int GetMessageString(u8 *, int);
unsigned char SetEditorControlByIndex(u8 *, int, int, int);
}

extern "C" void
RefreshEditorCoordinateControls(u8 *s, int refresh) {
  if (!refresh) {
    if (s[0x2b7f0] || s[0x2b7f2]) {
      (*(short *)(s + 0x2b82e)) = 0;
      (*(short *)(s + 0x2b832)) = 1;
    } else {
      (*(short *)(s + 0x2b82e)) =
          ReadSignedRuleBits(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 12, 8);
      (*(short *)(s + 0x2b832)) =
          ReadSignedRuleBits(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 20, 8);
    }
  } else {
    (*(short *)(s + 0x2b82e)) =
        ReadSignedRuleBits(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 12, 8);
    (*(short *)(s + 0x2b832)) =
        ReadSignedRuleBits(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 20, 8);
  }
  short limit = ((*(u8 **)(target_021cad24 + 0xb2c))[0xe605] == 1 ? 2 : 1) * 32;
  if ((*(short *)(s + 0x2b82e)) > limit)
    (*(short *)(s + 0x2b82e)) = limit;
  if ((*(short *)(s + 0x2b832)) > limit)
    (*(short *)(s + 0x2b832)) = limit;
  ShowSlidingEditorControl_022032e4(
      s,
      ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 4, 8), 0,
          1) == 0
          ? s + 0x1c450
          : s + 0x1d460,
      refresh, 1);
  RefreshEditorRangeControls(s);
  SeekControlAnimationToEnd(s + 0x1ddd8);
  SeekControlAnimationToEnd(s + 0x1e5e0);
  PositionEditorList(s);
  DrawEditorPromptBackground(
      s, s + 0x2528,
      GetMessageString(
          target_021a2760,
          0x140085 + ClampUnsigned_021e389c(
                         ReadRuleBits(
                             s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 4, 8),
                         0, 1)));
  ResetEditorPanelControlVisibility(s);
  LoadEditorFrameTilemap(s);
  {
    int active = SetEditorControlByIndex(s, *(int *)(s + 0x2b768),
                                 *(int *)(s + 0x2b76c), *(int *)(s + 0x2b808));
    s[117512] = (s[117512] & ~128) | ((active & 1) << 7);
  }
  {
    int active = SetEditorControlByIndex(s, *(int *)(s + 0x2b768),
                                 *(int *)(s + 0x2b76c), *(int *)(s + 0x2b808));
    s[121624] = (s[121624] & ~128) | ((active & 1) << 7);
  }
  {
    int active = SetEditorControlByIndex(s, *(int *)(s + 0x2b768),
                                 *(int *)(s + 0x2b76c), *(int *)(s + 0x2b808));
    s[121992] = (s[121992] & ~128) | ((active & 1) << 7);
  }
}
