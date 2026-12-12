/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreEditorModeControls ov019_022051d8_usa_RestoreEditorModeControls
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define IsRuleLocked target_022064a0
#define gNoCallback target_020bfc00
#define gBgLayers target_021a0ad0
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetEditorInputMode2 target_02204418
#define FillTilemapSequence target_02009770
#define DrawSpeedButtonLabels target_021f7084
#define LoadEditorFrameTilemap target_021f80b0
#define LoadEditorRegionTilemap_021f81ac target_021f81ac
#define LoadEditorRegionModeTilemap target_021f8464
#define IsRuleItemLocked target_02206510
#define gSaveManagerHigh target_021cad24
#define FillTilemapRange target_02008e20
#define SetControlOffsetX target_0200f520
#define SetEntryAnimation target_02011960
#define ReadRuleBits target_0202d690
#define IsObjectRuleSlotUsed target_02030a34
#define ClampUnsigned_021e389c target_021e389c
#define HideInactiveEditorPanel target_021e9ca4
#define DrawObjectRuleList target_021f6a54
#define RefreshEditorArtNames target_021f6e88
#define DrawMenuLabels_021f6f14 target_021f6f14
#define DrawWinConditionGroupList target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RestoreEditorBackgroundLayers target_021f840c
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define UpdateRegionPopupButtons target_021fc8a0
#define RefreshWinGroupToolbar target_021fccf0
#define RefreshEditorObjectToolbar target_021fd5b0
#define RefreshRowButtonLabels target_021ff8c8
#define DrawEditorRegionPreviewBox target_022018bc
#define ShowObjectInfoPanel target_02203568
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
typedef int s32;
typedef unsigned u32;
/* One-bit views of a control's flag bytes: the mask forms compile
 * differently (see the module doc). */
struct EditorFlags {
  unsigned char enabled : 1, unused : 2, focus : 1, rest : 4;
};
extern "C" {
extern MemberCallbackRecord gNoCallback;  /* the empty callback */
extern u8 gBgLayers;   /* tile layer (probably main screen) */
extern u8 target_021a0b0c;   /* tile layer of the label canvas */
extern u8 gSaveManagerHigh;
extern u8 target_0220f170;   /* the Menu/GTC background archive */
extern u8 target_0220f334;   /* Menu/GTC tilemaps of the object-order view */
extern u8 target_0220f344;
extern u8 target_0220f444;   /* Menu/GTC tilemap of the object choice */
void SetControlVisibility(void *, int visible);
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
int DrawObjectRuleList(void *);
int RefreshEditorArtNames(void *);
int DrawMenuLabels_021f6f14(void *);
int DrawSpeedButtonLabels(void *);
int DrawWinConditionGroupList(void *);
int LoadEditorModePanelTilemapA(void *);
int LoadEditorFrameTilemap(void *);
int LoadEditorOptionTilemap_021f80f8(void *);
int LoadEditorRegionTilemap_021f81ac(void *, int);
int RestoreEditorBackgroundLayers(void *);
int LoadEditorRegionModeTilemap(void *);
int LoadEditorMenuRowsTilemap(void *);
int RefreshObjectSlotEditButtons(void *);
int UpdateRegionPopupButtons(void *);
int RefreshWinGroupToolbar(void *);
int RefreshEditorObjectToolbar(void *, int, int, int);
int target_021fe774(void *);
int RefreshRowButtonLabels(void *);
int DrawEditorRegionPreviewBox(void *);
int ShowObjectInfoPanel(void *);
int SetEditorInputMode1(void *);
int SetEditorInputMode2(void *);
/* Returns 1 when the rule may not be edited (see the lock tests). */
int IsRuleLocked(void *, int object, int rule);
/* Returns 1 when the rule item may not be edited. */
int IsRuleItemLocked(void *, int object, int rule, int item);
}
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))

/* Puts the view of the current state back after a panel has closed: clears
 * CONTROL_BUSY on the scene control, stops and hides previewPanel's
 * onFinish, panelECD8 and the two list panels, resets toolbar [3]. Then by
 * state: the object view (0) enables its toolbar buttons, [6]/[19] when
 * the picked object's rule may be edited and [7] when it is locked; the
 * rule list (1) and the win-condition groups (64) show rulePanel with
 * their rows and toolbar; state 2 (probably the object order) shows
 * panel21678 and its background. Every set-up state shows its panel again
 * (the state-to-panel table of the module doc comes from here). */
extern "C" void RestoreEditorModeControls(MicrogameEditor *editor) {
  int enableFocus;
  s32 mode;
  s32 panelMode;
  s32 enableFirst;
  s32 enableSecond;
  s32 enableObjectControl;

  editor->control.flags &= ~CONTROL_BUSY;
  *(MemberCallbackRecord *)&editor->previewPanel.onFinish = gNoCallback;
  SetControlVisibility(&editor->panelECD8, 0);
  *(MemberCallbackRecord *)&editor->panelECD8.onUpdate = gNoCallback;
  SetControlVisibility(&editor->listPanelB, 0);
  SetControlVisibility(&editor->listPanelA, 0);
  *(MemberCallbackRecord *)&editor->listPanelA.onUpdate = gNoCallback;
  SetControlOffsetX(&editor->controls2AC8[3], 0x20);
  SetEntryAnimation(&editor->controls2AC8[3], 0, 0);
  mode = editor->state.current;
  switch (mode) {
  case EDITOR_TOP:
    SetAnimationActive(&editor->controls2AC8[0], 1);
    SetAnimationActive(&editor->controls2AC8[1], 1);
    SetAnimationActive(&editor->controls2AC8[4], 1);
    SetAnimationActive(&editor->controls2AC8[5], 1);
    if (IsRuleLocked(editor, editor->chosenObject, editor->rule) == 0) {
      enableFirst = 1;
    } else {
      enableFirst = 0;
    }
    SetAnimationActive(&editor->controls2AC8[6], enableFirst);
    SetAnimationActive(&editor->controls2AC8[7],
                       IsRuleLocked(editor, editor->chosenObject, editor->rule));
    if (IsRuleLocked(editor, editor->chosenObject, editor->rule) == 0) {
      enableSecond = 1;
    } else {
      enableSecond = 0;
    }
    SetAnimationActive(&editor->controls2AC8[19], enableSecond);
    SetAnimationActive(&editor->controls2AC8[13], 1);
    SetAnimationActive(&editor->controls2AC8[23], 1);
    SetAnimationActive(&editor->controls2AC8[24], 1);
    SetAnimationActive(&editor->controls2AC8[25], 1);
    RefreshEditorObjectToolbar(editor, 1, 0, 0);
    return;
  case EDITOR_OBJECT_RULE:
    SetEditorInputMode2(editor);
    IsObjectRuleSlotUsed(EDITED_GAME, editor->object, editor->rule);
    SetAnimationActive(&editor->controls2AC8[2], 1);
    if (IsRuleLocked(editor, editor->chosenObject, editor->rule) == 0) {
      enableObjectControl = 1;
    } else {
      enableObjectControl = 0;
    }
    SetAnimationActive(&editor->controls2AC8[6], enableObjectControl);
    SetAnimationActive(&editor->controls2AC8[7],
                       IsRuleLocked(editor, editor->chosenObject, editor->rule));
    SetControlVisibility(&editor->rulePanel, 1);
    DrawObjectRuleList(editor);
    LoadEditorModePanelTilemapA(editor);
    RefreshObjectSlotEditButtons(editor);
    return;
  case 2:
    SetEditorInputMode2(editor);
    SetAnimationActive(&editor->sceneControlC84, 1);
    ((EditorFlags *)&editor->controls2AC8[29].inputFlags)->enabled = 1;
    ((EditorFlags *)&editor->controls2AC8[28].inputFlags)->enabled = 1;
    GetSpriteTileOffsetForEngine(editor->tileGraphics[0]);
    SetControlVisibility(&editor->panel21678, 1);
    ((EditorFlags *)&editor->panel22F28.flags40)->enabled = 1;
    /* CONTROL_VISIBLE of panel22F28, in the shift form the code uses. */
    if (((u32)(editor->panel22F28.flags << 0x1C) >> 0x1F) != 0) {
      LoadTwoResources(&target_0220f170);
      LoadScreenTilemap(&gBgLayers, &target_0220f344, 0, 0);
      FillTilemapSequence(&target_021a0b0c, 3, 4, 0x1E1, 0x20, 5);
      return;
    }
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(&gBgLayers, &target_0220f334, 0, 0);
    FillTilemapSequence(&target_021a0b0c, 3, 4, 0x1E1, 0x20, 5);
    return;
  case EDITOR_WIN_GROUP:
    SetEditorInputMode2(editor);
    ((EditorFlags *)&editor->controls2AC8[2].inputFlags)->enabled = 1;
    ((EditorFlags *)&editor->controls2AC8[6].inputFlags)->enabled =
        !(IsRuleItemLocked(editor, editor->object, editor->rule, editor->item));
    editor->controls2AC8[7].inputFlags =
        (editor->controls2AC8[7].inputFlags & ~CONTROL_ENABLED) |
        ((IsRuleItemLocked(editor, editor->object, editor->rule, editor->item)) & 1);
    SetControlVisibility(&editor->rulePanel, 1);
    DrawWinConditionGroupList(editor);
    LoadEditorMenuRowsTilemap(editor);
    RefreshWinGroupToolbar(editor);
    return;
  default:
    SetEditorInputMode1(editor);
    SetAnimationActive(&editor->sceneControlC84, 1);
    ((EditorFlags *)&editor->controls2AC8[11].inputFlags)->enabled = 1;
    ((EditorFlags *)&editor->controls2AC8[9].inputFlags)->enabled = 1;
    panelMode = editor->state.current;
    switch (panelMode) {
    /* Option grids. */
    case 14:
    case 27:
    case 30:
    case 31:
    case 49:
    case 60:
    case 61:
    case 62:
      SetControlVisibility(&editor->optionPanel, 1);
      target_021fe774(editor);
      return;
    /* Row choices. */
    case 5:
    case 6:
    case 7:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 24:
    case 25:
    case 32:
    case 33:
    case 37:
    case 41:
    case 42:
    case 43:
    case 50:
    case 56:
    case 57:
    case 67:
      SetControlVisibility(&editor->rowPanel, 1);
      RefreshRowButtonLabels(editor);
      return;
    /* Object choices. */
    case 10:
    case 21:
    case 23:
    case 35:
    case 46:
    case 48:
    case 53:
    case 66:
      SetControlVisibility(&editor->objectPanel, 1);
      LoadTwoResources(&target_0220f170);
      LoadScreenTilemap(&gBgLayers, &target_0220f444, 0, 0);
      FillTilemapRange(&target_021a0b0c, 0);
      ShowObjectInfoPanel(editor);
      HideInactiveEditorPanel(editor);
      return;
    /* Positions. */
    case 8:
    case 11:
    case 34:
    case 36:
    case 38:
    case 44:
    case 47:
    case 54:
      SetControlVisibility(&editor->positionPanel, 1);
      GetSpriteTileOffsetForEngine(editor->tileGraphics[0]);
      /* CONTROL_VISIBLE of referenceSprite, in the shift form. */
      if (((u32)(editor->referenceSprite.flags << 0x1C) >> 0x1F) == 0) {
        enableFocus = 1;
      } else {
        enableFocus = 0;
      }
      LoadEditorRegionTilemap_021f81ac(editor, enableFocus);
      return;
    /* Areas. */
    case 9:
    case 22:
    case 45:
    case 51:
      ((EditorFlags *)&editor->controls2AC8[9].inputFlags)->enabled = editor->motionPreview;
      SetControlVisibility(&editor->areaPanel, 1);
      GetSpriteTileOffsetForEngine(editor->tileGraphics[0]);
      LoadEditorRegionTilemap_021f81ac(editor, 1);
      DrawEditorRegionPreviewBox(editor);
      UpdateRegionPopupButtons(editor);
      return;
    /* A time: condition bits 4-11 pick one time or a range. */
    case 17:
      if (ClampUnsigned_021e389c(
              ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 8),
              0, 1) == 0) {
        SetControlVisibility(&editor->timePanel, 1);
      } else {
        SetControlVisibility(&editor->timeRangePanel, 1);
      }
      LoadEditorFrameTilemap(editor);
      return;
    /* Art choices. */
    case 3:
    case 26:
    case 58:
      SetControlVisibility(&editor->artPanel, 1);
      RefreshEditorArtNames(editor);
      LoadEditorFrameTilemap(editor);
      return;
    /* Art playback. */
    case 4:
    case 59:
      SetControlVisibility(&editor->artPlaybackPanel, 1);
      DrawMenuLabels_021f6f14(editor);
      LoadEditorOptionTilemap_021f80f8(editor);
      return;
    /* Direction. */
    case 39:
      SetControlVisibility(&editor->directionPanel, 1);
      RestoreEditorBackgroundLayers(editor);
      return;
    /* Speeds. */
    case 40:
      SetControlVisibility(&editor->speedPanel, 1);
      DrawSpeedButtonLabels(editor);
      LoadEditorRegionModeTilemap(editor);
      return;
    /* Kept apart from case 40: merged, the code compiles differently. */
    case 52:
    case 55:
      SetControlVisibility(&editor->speedPanel, 1);
      DrawSpeedButtonLabels(editor);
      LoadEditorRegionModeTilemap(editor);
      return;
    default:
      return;
    }
    break;
  }
}
