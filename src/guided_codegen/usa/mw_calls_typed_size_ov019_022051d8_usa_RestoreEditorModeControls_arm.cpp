/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreEditorModeControls ov019_022051d8_usa_RestoreEditorModeControls
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define IsEditorFeatureUnlocked_RuleBitsSet target_022064a0
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetEditorInputMode2 target_02204418
#define FillTilemapSequence target_02009770
#define DrawMenuLabels_021f7084 target_021f7084
#define LoadEditorFrameTilemap target_021f80b0
#define LoadEditorRegionTilemap_021f81ac target_021f81ac
#define LoadEditorRegionModeTilemap target_021f8464
#define SetEditorControlByIndex target_02206510
#define FillTilemapRange target_02008e20
#define SetControlOffsetX target_0200f520
#define SetEntryAnimation target_02011960
#define ReadRuleBits target_0202d690
#define IsObjectRuleSlotUsed target_02030a34
#define ClampUnsigned_021e389c target_021e389c
#define HideInactiveEditorPanel target_021e9ca4
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define RefreshEditorObjectNames target_021f6e88
#define DrawMenuLabels_021f6f14 target_021f6f14
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RestoreEditorBackgroundLayers target_021f840c
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define UpdateRegionPopupButtons target_021fc8a0
#define RefreshEditorSlotButtons target_021fccf0
#define RefreshEditorObjectToolbar target_021fd5b0
#define RefreshEditorActionFocus target_021ff8c8
#define DrawEditorRegionPreviewBox target_022018bc
#define ShowEditorCursorWidget target_02203568
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
typedef int s32;
typedef unsigned u32;
struct EditorFlags {
  unsigned char enabled : 1, unused : 2, focus : 1, rest : 4;
};
extern "C" {
extern u8 target_021a0ad0;
extern u8 target_021a0b0c;
extern u8 target_021cad24;
extern u8 target_0220f170;
extern u8 target_0220f334;
extern u8 target_0220f344;
extern u8 target_0220f444;
int LoadTwoResources(void *);
int FillTilemapRange(void *, int);
int LoadScreenTilemap(void *, void *, int, int);
int FillTilemapSequence(void *, int, int, int, int, int);
int SetAnimationActive(void *, int);
int SetControlOffsetX(void *, int);
int SetEntryAnimation(void *, int, int);
int GetSpriteTileOffsetForEngine(void *);
int ReadRuleBits(void *, int, int);
int IsObjectRuleSlotUsed(int, int, int);
int ClampUnsigned_021e389c(int, int, int);
int HideInactiveEditorPanel(void *);
int DrawMenuRowMessages_021f6a54(void *);
int RefreshEditorObjectNames(void *);
int DrawMenuLabels_021f6f14(void *);
int DrawMenuLabels_021f7084(void *);
int DrawMenuRowMessages_021f7188(void *);
int LoadEditorModePanelTilemapA(void *);
int LoadEditorFrameTilemap(void *);
int LoadEditorOptionTilemap_021f80f8(void *);
int LoadEditorRegionTilemap_021f81ac(void *, int);
int RestoreEditorBackgroundLayers(void *);
int LoadEditorRegionModeTilemap(void *);
int LoadEditorMenuRowsTilemap(void *);
int RefreshObjectSlotEditButtons(void *);
int UpdateRegionPopupButtons(void *);
int RefreshEditorSlotButtons(void *);
int RefreshEditorObjectToolbar(void *, int, int, int);
int target_021fe774(void *);
int RefreshEditorActionFocus(void *);
int DrawEditorRegionPreviewBox(void *);
int ShowEditorCursorWidget(void *);
int SetEditorInputMode1(void *);
int SetEditorInputMode2(void *);
int IsEditorFeatureUnlocked_RuleBitsSet(void *, int, int);
int SetEditorControlByIndex(void *, int, int, int);
}
struct EditorModeState {
  u8 pad177968[1840];
  s32 mode;
  u8 pad178024[52];
  s32 objectIndex;
  s32 slotIndex;
  u8 pad178152[120];
  s32 recordIndex;
  u8 pad178184[28];
  s32 actionIndex;
  u8 pad178196[8];
  s32 selectedObject;
  u8 pad178220[20];
  u8 regionFlag;
};

extern "C" void RestoreEditorModeControls(u8 *editor) {
  int enableFocus;
  s32 mode;
  s32 panelMode;
  s32 enableFirst;
  s32 enableSecond;
  s32 enableObjectControl;
  s32 enableActionControl;

  (*(u8 *)((u8 *)editor + 0x58)) = (u8)((*(u8 *)((u8 *)editor + 0x58)) & ~0x80);
  *(MemberCallbackRecord *)(editor + 0xECB4) = target_020bfc00;
  SetControlVisibility(editor + 0xECD8, 0);
  *(MemberCallbackRecord *)(editor + 0xED34) = target_020bfc00;
  SetControlVisibility(editor + 0x12768, 0);
  SetControlVisibility(editor + 0x11C80, 0);
  *(MemberCallbackRecord *)(editor + 0x11CDC) = target_020bfc00;
  SetControlOffsetX(editor + 0x2F18, 0x20);
  SetEntryAnimation(editor + 0x2F18, 0, 0);
  mode = ((EditorModeState *)(editor + 0x2b000))->mode;
  switch (mode) {
  case 0x0:
    SetAnimationActive(editor + 0x2AC8, 1);
    SetAnimationActive(editor + 0x2C38, 1);
    SetAnimationActive(editor + 0x3088, 1);
    SetAnimationActive(editor + 0x31F8, 1);
    if (IsEditorFeatureUnlocked_RuleBitsSet(
            editor, ((EditorModeState *)(editor + 0x2b000))->selectedObject,
            ((EditorModeState *)(editor + 0x2b000))->slotIndex) == 0) {
      enableFirst = 1;
    } else {
      enableFirst = 0;
    }
    SetAnimationActive(editor + 0x3368, enableFirst);
    SetAnimationActive(
        editor + 0x34D8,
        IsEditorFeatureUnlocked_RuleBitsSet(editor,
                        ((EditorModeState *)(editor + 0x2b000))->selectedObject,
                        ((EditorModeState *)(editor + 0x2b000))->slotIndex));
    if (IsEditorFeatureUnlocked_RuleBitsSet(
            editor, ((EditorModeState *)(editor + 0x2b000))->selectedObject,
            ((EditorModeState *)(editor + 0x2b000))->slotIndex) == 0) {
      enableSecond = 1;
    } else {
      enableSecond = 0;
    }
    SetAnimationActive(editor + 0x4618, enableSecond);
    SetAnimationActive(editor + 0x3D78, 1);
    SetAnimationActive(editor + 0x4BD8, 1);
    SetAnimationActive(editor + 0x4D48, 1);
    SetAnimationActive(editor + 0x4EB8, 1);
    RefreshEditorObjectToolbar(editor, 1, 0, 0);
    return;
  case 0x1:
    SetEditorInputMode2(editor);
    IsObjectRuleSlotUsed((*(s32 *)((u8 *)&target_021cad24 + 0xB2C)),
                    ((EditorModeState *)(editor + 0x2b000))->objectIndex,
                    ((EditorModeState *)(editor + 0x2b000))->slotIndex);
    SetAnimationActive(editor + 0x2DA8, 1);
    if (IsEditorFeatureUnlocked_RuleBitsSet(
            editor, ((EditorModeState *)(editor + 0x2b000))->selectedObject,
            ((EditorModeState *)(editor + 0x2b000))->slotIndex) == 0) {
      enableObjectControl = 1;
    } else {
      enableObjectControl = 0;
    }
    SetAnimationActive(editor + 0x3368, enableObjectControl);
    SetAnimationActive(
        editor + 0x34D8,
        IsEditorFeatureUnlocked_RuleBitsSet(editor,
                        ((EditorModeState *)(editor + 0x2b000))->selectedObject,
                        ((EditorModeState *)(editor + 0x2b000))->slotIndex));
    SetControlVisibility(editor + 0x147E0, 1);
    DrawMenuRowMessages_021f6a54(editor);
    LoadEditorModePanelTilemapA(editor);
    RefreshObjectSlotEditButtons(editor);
    return;
  case 0x2:
    SetEditorInputMode2(editor);
    SetAnimationActive(editor + 0xC84, 1);
    ((EditorFlags *)(editor + 0x54A4))->enabled = 1;
    ((EditorFlags *)(editor + 0x5334))->enabled = 1;
    GetSpriteTileOffsetForEngine(editor + 0x2B978);
    SetControlVisibility(editor + 0x21678, 1);
    ((EditorFlags *)(editor + 0x22F68))->enabled = 1;
    if (((u32)((*(u8 *)((u8 *)editor + 0x22F48)) << 0x1C) >> 0x1F) != 0) {
      LoadTwoResources(&target_0220f170);
      LoadScreenTilemap(&target_021a0ad0, &target_0220f344, 0, 0);
      FillTilemapSequence(&target_021a0b0c, 3, 4, 0x1E1, 0x20, 5);
      return;
    }
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(&target_021a0ad0, &target_0220f334, 0, 0);
    FillTilemapSequence(&target_021a0b0c, 3, 4, 0x1E1, 0x20, 5);
    return;
  case 0x40:
    SetEditorInputMode2(editor);
    ((EditorFlags *)(editor + 0x2DD4))->enabled = 1;
    ((EditorFlags *)(editor + 0x3394))->enabled = !(SetEditorControlByIndex(
        editor, ((EditorModeState *)(editor + 0x2b000))->objectIndex,
        ((EditorModeState *)(editor + 0x2b000))->slotIndex,
        ((EditorModeState *)(editor + 0x2b000))->actionIndex));
    editor[0x3504] =
        (editor[0x3504] & ~1) |
        ((SetEditorControlByIndex(
             editor, ((EditorModeState *)(editor + 0x2b000))->objectIndex,
             ((EditorModeState *)(editor + 0x2b000))->slotIndex,
             ((EditorModeState *)(editor + 0x2b000))->actionIndex)) &
         1);
    SetControlVisibility(editor + 0x147E0, 1);
    DrawMenuRowMessages_021f7188(editor);
    LoadEditorMenuRowsTilemap(editor);
    RefreshEditorSlotButtons(editor);
    return;
  default:
    SetEditorInputMode1(editor);
    SetAnimationActive(editor + 0xC84, 1);
    ((EditorFlags *)(editor + 0x3AC4))->enabled = 1;
    ((EditorFlags *)(editor + 0x37E4))->enabled = 1;
    panelMode = ((EditorModeState *)(editor + 0x2b000))->mode;
    switch (panelMode) {
    case 0xE:
    case 0x1B:
    case 0x1E:
    case 0x1F:
    case 0x31:
    case 0x3C:
    case 0x3D:
    case 0x3E:
      SetControlVisibility(editor + 0x167C0, 1);
      target_021fe774(editor);
      return;
    case 0x5:
    case 0x6:
    case 0x7:
    case 0xF:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x19:
    case 0x20:
    case 0x21:
    case 0x25:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x32:
    case 0x38:
    case 0x39:
    case 0x43:
      SetControlVisibility(editor + 0x17868, 1);
      RefreshEditorActionFocus(editor);
      return;
    case 0xA:
    case 0x15:
    case 0x17:
    case 0x23:
    case 0x2E:
    case 0x30:
    case 0x35:
    case 0x42:
      SetControlVisibility(editor + 0xA9F8, 1);
      LoadTwoResources(&target_0220f170);
      LoadScreenTilemap(&target_021a0ad0, &target_0220f444, 0, 0);
      FillTilemapRange(&target_021a0b0c, 0);
      ShowEditorCursorWidget(editor);
      HideInactiveEditorPanel(editor);
      return;
    case 0x8:
    case 0xB:
    case 0x22:
    case 0x24:
    case 0x26:
    case 0x2C:
    case 0x2F:
    case 0x36:
      SetControlVisibility(editor + 0x1EDE8, 1);
      GetSpriteTileOffsetForEngine(editor + 0x2B978);
      if (((u32)((*(u8 *)((u8 *)editor + 0x1F448)) << 0x1C) >> 0x1F) == 0) {
        enableFocus = 1;
      } else {
        enableFocus = 0;
      }
      LoadEditorRegionTilemap_021f81ac(editor, enableFocus);
      return;
    case 0x9:
    case 0x16:
    case 0x2D:
    case 0x33:
      ((EditorFlags *)(editor + 0x37E4))->enabled =
          ((EditorModeState *)(editor + 0x2b000))->regionFlag;
      SetControlVisibility(editor + 0x1F540, 1);
      GetSpriteTileOffsetForEngine(editor + 0x2B978);
      LoadEditorRegionTilemap_021f81ac(editor, 1);
      DrawEditorRegionPreviewBox(editor);
      UpdateRegionPopupButtons(editor);
      return;
    case 0x11:
      if (ClampUnsigned_021e389c(
              ReadRuleBits(
                  editor + 0x2B770 +
                      (((EditorModeState *)(editor + 0x2b000))->recordIndex *
                       8),
                  4, 8),
              0, 1) == 0) {
        SetControlVisibility(editor + 0x1C450, 1);
      } else {
        SetControlVisibility(editor + 0x1D460, 1);
      }
      LoadEditorFrameTilemap(editor);
      return;
    case 0x3:
    case 0x1A:
    case 0x3A:
      SetControlVisibility(editor + 0x18070, 1);
      RefreshEditorObjectNames(editor);
      LoadEditorFrameTilemap(editor);
      return;
    case 0x4:
    case 0x3B:
      SetControlVisibility(editor + 0x1B518, 1);
      DrawMenuLabels_021f6f14(editor);
      LoadEditorOptionTilemap_021f80f8(editor);
      return;
    case 0x27:
      SetControlVisibility(editor + 0x1F788, 1);
      RestoreEditorBackgroundLayers(editor);
      return;
    case 0x28:
      SetControlVisibility(editor + 0x20948, 1);
      DrawMenuLabels_021f7084(editor);
      LoadEditorRegionModeTilemap(editor);
      return;
    case 0x34:
    case 0x37:
      SetControlVisibility(editor + 0x20948, 1);
      DrawMenuLabels_021f7084(editor);
      LoadEditorRegionModeTilemap(editor);

      return;
    default:
      return;
    }
    break;
  }
}
