/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorRegionBounds ov019_02201284_usa_LoadEditorRegionBounds
#define ReadSignedRuleBits target_0202d6f8
#define DrawEditorPromptBackground target_02038ca0
#define GetMessageString target_0200c3cc
#define ConfigureEditorCursor target_02203a44
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ResetEditorPanelControlVisibility target_021fc9c0
#define SetEditorControlByIndex target_02206510
#define RestartMicrogameRuntime target_01ff9d5c
#define StartEditorObjectMotionPreview target_021f908c
#define UpdateRegionPopupButtons target_021fc8a0
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadEditorRegionTilemap_021f81ac target_021f81ac
#define DrawEditorRegionPreviewBox target_022018bc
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
#define RefreshEditorRangeControls target_021fb614
#define PositionEditorList target_02203818
#define LoadEditorFrameTilemap target_021f80b0
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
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
void RestartMicrogameRuntime(u8 *), StartEditorObjectMotionPreview(u8 *), ConfigureEditorCursor(u8 *),
    UpdateRegionPopupButtons(u8 *), GetSpriteTileOffsetForEngine(u8 *), LoadEditorRegionTilemap_021f81ac(u8 *, int),
    DrawEditorRegionPreviewBox(u8 *);
}

extern "C" void LoadEditorRegionBounds(u8 *s, int refresh) {
  *(u8 **)(s + 0x2b9a0) = s + 0x5ed08;
  RestartMicrogameRuntime(s + 0x2b99c);
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    s[0x2b82c] = 0;
    s[0x2b83e] = 0;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 9:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 17, 10);
      *(short *)(s + 178224) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 27, 10);
      *(short *)(s + 178226) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 37, 10);
      *(short *)(s + 178228) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 47, 10);
      break;
    case 22:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          ReadSignedRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 10, 10);
      *(short *)(s + 178224) =
          ReadSignedRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 20, 10);
      *(short *)(s + 178226) =
          ReadSignedRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 30, 10);
      *(short *)(s + 178228) =
          ReadSignedRuleBits(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 40, 10);
      break;
    case 45:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 22, 10);
      *(short *)(s + 178224) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 32, 10);
      *(short *)(s + 178226) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 42, 10);
      *(short *)(s + 178228) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 52, 10);
      break;
    case 51:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 15, 10);
      *(short *)(s + 178224) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 25, 10);
      *(short *)(s + 178226) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 35, 10);
      *(short *)(s + 178228) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 45, 10);
      break;
    default:
      s[0x2b82c] = 0;
      s[0x2b83e] = 0;
      break;
    }
  }
  (*(int *)(s + 178216)) = 0;
  ShowSlidingEditorControl_022032e4(s, s + 0x1f540, refresh, 1);
  *(short *)(s + 0x1f632) = 128;
  *(short *)(s + 0x1f634) = 96;
  if ((*(int *)(s + 177968)) == 51) {
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178692) = 3;
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178712) = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0, 3);
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178716) = 0;
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178696) = 2;
  }
  if ((*(int *)(s + 177968)) == 9 || (*(int *)(s + 177968)) == 45 ||
      (*(int *)(s + 177968)) == 51) {
    StartEditorObjectMotionPreview(s);
    ConfigureEditorCursor(s);
  } else
    ConfigureEditorCursor(s);
  switch ((*(int *)(s + 177968))) {
  case 9:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310870));
    break;
  case 22:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310845));
    break;
  case 45:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310821));
    break;
  case 51:
    DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, 1310834));
    break;
  }
  ResetEditorPanelControlVisibility(s);
  UpdateRegionPopupButtons(s);
  GetSpriteTileOffsetForEngine(s + 0x2b978);
  LoadEditorRegionTilemap_021f81ac(s, 1);
  DrawEditorRegionPreviewBox(s);
  int active = SetEditorControlByIndex(s, (*(int *)(s + 178024)),
                               (*(int *)(s + 178028)), (*(int *)(s + 178184)));
  s[0x1f638] = (s[0x1f638] & ~128) | ((active & 1) << 7);
}
