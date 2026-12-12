/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectToolbar ov019_021fd5b0_usa_RefreshEditorObjectToolbar
#define SetAnimationActive target_0200ee2c
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define PositionEditorPanel_02204278 target_02204278
#define SetEntryAnimation target_02011960
#define CountActiveMicrogameObjects target_020313b4
#define IsEditorFeatureUnlocked_AnyRuleSet target_02206430
#define SetEditorControlByIndex target_02206510
#define IsEditorFeatureUnlocked target_022063dc
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetEditorInputMode1 target_022043bc
#define RebuildEditorObjectDrawList target_021fcaf0
#define ShowEditorCursorWidget target_02203568
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetAnimationCallback target_0200ee5c
#define LoadObjectToolbarBgTilemap target_021f77f8
#define InitializeEditorOverlayWidgets target_021f8960
#define UpdateSelectedObjectIcon target_021f89e4
#define UpdateObjectSelectorButtons target_021f8a94
#define LoadEditorBackgrounds target_021f168c
#define GetEditorToolbarOffset target_02203634
#define IsObjectRuleSlotUsed target_02030a34
#define IsMicrogameObjectInUse target_02030d0c
#define SetAllObjectsField target_02034460
#define StartEditorObjectMotionPreview target_021f908c
#define LoadEditorCursorTilemap_021f7950 target_021f7950
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void SetAllObjectsField(u8 *, int), StartEditorObjectMotionPreview(u8 *), GetSpriteTileOffsetForEngine(u8 *),
    LoadEditorCursorTilemap_021f7950(u8 *, int);
}
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void SetEditorInputMode1(u8 *), RebuildEditorObjectDrawList(u8 *), ShowEditorCursorWidget(u8 *),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    PositionEditorPanel_02204278(u8 *, MemberCallbackRecord), CloseControlIfOpen(u8 *),
    SetAnimationActive(u8 *, int), SetEntryAnimation(u8 *, int, int),
    LoadObjectToolbarBgTilemap(u8 *, int), InitializeEditorOverlayWidgets(u8 *), UpdateSelectedObjectIcon(u8 *),
    UpdateObjectSelectorButtons(u8 *, int, int, int, int, int, int),
    LoadEditorBackgrounds(u8 *, int);
int GetEditorToolbarOffset(u8 *), target_02206b60(u8 *),
    IsObjectRuleSlotUsed(u8 *, int, int), CountActiveMicrogameObjects(u8 *),
    IsEditorFeatureUnlocked_AnyRuleSet(u8 *, int), SetEditorControlByIndex(u8 *, int, int, int),
    IsEditorFeatureUnlocked(u8 *), IsMicrogameObjectInUse(u8 *, int);
}

extern "C" void RefreshEditorObjectToolbar(u8 *s, int reset,
                                                              int refresh,
                                                              int mode) {
  s[0x58] &= ~128;
  SetEditorInputMode1(s);
  int selected = (*(int *)(s + 178196)) != -1;
  int empty = 0;
  if (selected && !IsObjectRuleSlotUsed((*(u8 **)(target_021cad24 + 0xb2c)),
                                   (*(int *)(s + 178196)), 0))
    empty = 1;
  if (reset)
    RebuildEditorObjectDrawList(s);
  SetControlVisibility(s + 0x5028, 1);
  SetControlVisibility(s + 0x5198, 1);
  SetControlVisibility(s + 0x7bc8, (*(int *)(s + 177988)) == 0);
  SetControlVisibility(s + 0xa9f8, (*(int *)(s + 177988)) == 1);
  SetControlVisibility(s + 0xaad0, 1);
  if (selected) {
    if (refresh)
      ShowEditorCursorWidget(s);
  } else {
    MoveWidgetToAbsolutePositionAlt(s + 0xd8d0, 256, GetEditorToolbarOffset(s), 8, 4);
    SetAnimationCallback(s + 0xd8d0, 0, target_020bfc00);
  }
  if (refresh) {
    PositionEditorPanel_02204278(s, cursorCallback(64));
    CloseControlIfOpen(s + 0xec00);
  }
  if (!selected)
    PositionEditorPanel_02204278(s, target_020bfc00);
  SetAnimationActive(s + 0x2ac8, !selected);
  SetAnimationActive(s + 0x2c38, !selected);
  SetEntryAnimation(s + 0x2c38, target_02206b60(s), 0);
  CloseControlIfOpen(s + 0x2da8);
  SetAnimationActive(s + 0x2f18, selected && !empty);
  SetAnimationActive(
      s + 0x3088,
      !selected && CountActiveMicrogameObjects((*(u8 **)(target_021cad24 + 0xb2c))) >= 1);
  SetAnimationActive(
      s + 0x31f8,
      !selected && CountActiveMicrogameObjects((*(u8 **)(target_021cad24 + 0xb2c))) >= 2);
  SetAnimationActive(s + 0x3368, selected && !empty &&
                                  !IsEditorFeatureUnlocked_AnyRuleSet(s, (*(int *)(s + 178196))));
  SetAnimationActive(s + 0x34d8, selected && !empty &&
                                  IsEditorFeatureUnlocked_AnyRuleSet(s, (*(int *)(s + 178196))));
  SetAnimationActive(s + 0x37b8, 0);
  SetAnimationActive(s + 0x3a98, 0);
  SetAnimationActive(s + 0x3c08, 0);
  SetAnimationActive(s + 0x3d78, selected);
  SetAnimationActive(s + 0x4058, 0);
  SetAnimationActive(s + 0x41c8, 0);
  SetAnimationActive(s + 0x4338, 0);
  SetAnimationActive(s + 0x44a8, 0);
  SetAnimationActive(s + 0x4788, 0);
  SetAnimationActive(s + 0x48f8, 0);
  SetAnimationActive(s + 0x4a68, 0);
  SetAnimationActive(s + 0x4bd8, !selected);
  SetAnimationActive(s + 0x4d48, !selected);
  SetAnimationActive(s + 0x4eb8, !selected);
  if (target_021a2c24 == 4 && selected) {
    SetAnimationActive(s + 0x3648,
                    selected && empty &&
                        !SetEditorControlByIndex(s, (*(int *)(s + 178196)), 0, 6));
    SetAnimationActive(s + 0x4618,
                    selected && !empty &&
                        !SetEditorControlByIndex(s, (*(int *)(s + 178196)), 0, 6));
  } else {
    SetAnimationActive(s + 0x3648, selected && empty && !IsEditorFeatureUnlocked(s));
    SetAnimationActive(s + 0x4618, selected && !empty && !IsEditorFeatureUnlocked(s));
  }
  CloseControlIfOpen(s + 0x5308);
  CloseControlIfOpen(s + 0x5478);
  SetAnimationActive(s + 0x55e8, !selected);
  SetAnimationActive(s + 0x63b0, !selected);
  if (selected && !empty)
    SetEntryAnimation(s + 0x4618, 0,
                    IsMicrogameObjectInUse((*(u8 **)(target_021cad24 + 0xb2c)),
                                    (*(int *)(s + 178196)))
                        ? 2
                        : 0);
  if (selected)
    CloseControlIfOpen(s + 0x37b8);
  GetSpriteTileOffsetForEngine(s + 0x2b978);
  LoadObjectToolbarBgTilemap(s, !selected);
  InitializeEditorOverlayWidgets(s);
  UpdateSelectedObjectIcon(s);
  UpdateObjectSelectorButtons(s, mode, 0, 1, 1, 1, 0);
  LoadEditorBackgrounds(s, (*(int *)(s + 177968)) == 0);
  SetControlVisibility(s + 0x11c80, 0);
}
