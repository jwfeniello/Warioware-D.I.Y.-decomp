/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SuspendEditorPanelControls ov019_021e4714_usa_SuspendEditorPanelControls
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StopSoundHandle_02005be0 target_02005be0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define HideEditorPanelWithMotion target_02039864
#define FillTilemapRange target_02008e20
#define SetAnimationCallback target_0200ee5c
#define SetupSuspendPanelSlide target_02202e2c
#define GetEditorToolbarOffset target_02203634
#define gSaveManagerHigh target_021cad24
#define SetEntryAnimation target_02011960
#define IsObjectRuleSlotUsed target_02030a34
#define ResetEditorIdleTimer target_02039d3c
#define gBgLayers target_021a0ad0
#define InvalidateEditorListItems target_021fc764
#define SlideEditorControl_02202ecc target_02202ecc
#define PositionEditorPanel_0220421c target_0220421c
#define PositionEditorPanel_02204278 target_02204278
#define SetEditorInputMode1 target_022043bc
#define SetEditorBlendMode1 target_022043e8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
#include "wwdiy/microgame_editor.h"
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(void **)((u8 *)&gSaveManagerHigh + 0xB2C))
extern "C" {
/* The empty callback and the editor's member callbacks. */
extern MemberCallbackRecord gNoCallback, target_0220b5e0[];
int StopSoundHandle_02005be0(void *, int);
int FillTilemapRange(void *, int);
int SetControlVisibility(void *, int);
int SetAnimationActive(void *, int);
int SetAnimationCallback(void *, int, MemberCallbackRecord);
int MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
int SetEntryAnimation(void *, int, int);
int IsObjectRuleSlotUsed(void *, int, int);
int ActivateButtonAndPlaySound(MicrogameEditor *, void *, int, int, int);
int HideEditorPanelWithMotion(MicrogameEditor *);
int ResetEditorIdleTimer(MicrogameEditor *);
extern int gBgLayers;   /* main-screen tile layers */
extern int target_021a0b0c;
extern int gSaveManagerHigh;
int InvalidateEditorListItems(MicrogameEditor *);
int SetupSuspendPanelSlide(MicrogameEditor *, EditorPanel *);
int SlideEditorControl_02202ecc(...);
int GetEditorToolbarOffset(MicrogameEditor *);
int PositionEditorPanel_0220421c(MicrogameEditor *, MemberCallbackRecord);
int PositionEditorPanel_02204278(MicrogameEditor *, MemberCallbackRecord);
int SetEditorInputMode1(MicrogameEditor *);
int SetEditorBlendMode1(MicrogameEditor *);
}
/* Callback `i` of the table as a member of the scene control at 0x38:
 * the this adjustment is stored doubled, so 2 x 0x38 = 112. */
static inline MemberCallbackRecord adjustedCallback(int i) {
  MemberCallbackRecord c = target_0220b5e0[i];
  c.encodedThisAdjustment -= 112;
  return c;
}

/* The close button of the current view: animates it, starts a panel
 * transition (CONTROL_BUSY on the scene control) and stops sound29E0.
 * In the object view (EDITOR_TOP) it slides firstTabPanel to (0, 0) with
 * callback 130 for its arrival, slides previewPanel off the bottom (y 192),
 * deactivates most
 * toolbar controls (2 only when the chosen object exists, 8 only when it
 * does not), panels 55E8 and 63B0, hides firstTabPanel, objectPanel and
 * toolbar controls 26 and 27, and clears both main-screen tile layers. In
 * the rule list (EDITOR_OBJECT_RULE, EDITOR_WIN_GROUP) it slides rulePanel
 * away (SetupSuspendPanelSlide), objectInfoPanel off the right edge and
 * previewPanel to y 147, and deactivates toolbar controls 19-22, 2 and (for win
 * groups or a rule other than 0) 3. In the rule items (EDITOR_RULE_ITEM,
 * EDITOR_WIN_CONDITION) it saves the list scroll, slides ruleItemPanel
 * and objectInfoPanel away, deactivates sceneControlC84 and toolbar
 * controls 19-22, and marks the list items for redrawing. Always resets
 * the idle timer. */
extern "C" void SuspendEditorPanelControls(MicrogameEditor *editor,
                                           void *panel) {

  s32 occupied;
  s32 empty;

  if (IsObjectRuleSlotUsed(EDITED_GAME,
                      editor->chosenObject,
                      0) == 0) {
    empty = 1;
  } else {
    empty = 0;
  }
  switch (editor->state.current) {
  case EDITOR_TOP:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    editor->control.flags = (u8)(editor->control.flags | CONTROL_BUSY);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    MoveWidgetToAbsolutePositionAlt(&editor->firstTabPanel, 0, 0, 8, 4);
    *(MemberCallbackRecord *)&editor->firstTabPanel.onFinish = adjustedCallback(130);
    PositionEditorPanel_02204278(editor, gNoCallback);
    SetAnimationActive(&editor->controls2AC8[0], 0);
    SetAnimationActive(&editor->controls2AC8[1], 0);
    SetAnimationActive(&editor->controls2AC8[4], 0);
    SetAnimationActive(&editor->controls2AC8[5], 0);
    if (empty == 0) {
      occupied = 1;
    } else {
      occupied = 0;
    }
    SetAnimationActive(&editor->controls2AC8[2], occupied);
    SetAnimationActive(&editor->controls2AC8[8], empty);
    SetAnimationActive(&editor->controls2AC8[13], 0);
    SetAnimationActive(&editor->controls2AC8[19], 0);
    SetAnimationActive(&editor->controls2AC8[20], 0);
    SetAnimationActive(&editor->controls2AC8[21], 0);
    SetAnimationActive(&editor->controls2AC8[22], 0);
    SetAnimationActive(&editor->controls2AC8[23], 0);
    SetAnimationActive(&editor->controls2AC8[24], 0);
    SetAnimationActive(&editor->controls2AC8[25], 0);
    SetAnimationActive(&editor->panel55E8, 0);
    SetAnimationActive(&editor->panel63B0, 0);
    SetEntryAnimation(&editor->controls2AC8[2], 0, 0);
    HideEditorPanelWithMotion(editor);
    SetControlVisibility(&editor->firstTabPanel, 0);
    SetControlVisibility(&editor->objectPanel, 0);
    SetControlVisibility(&editor->controls2AC8[26], 0);
    SetControlVisibility(&editor->controls2AC8[27], 0);
    FillTilemapRange(&gBgLayers, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    break;
  case EDITOR_WIN_GROUP:
  case EDITOR_OBJECT_RULE:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    editor->control.flags = (u8)(editor->control.flags | CONTROL_BUSY);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    SetEditorInputMode1(editor);
    SetupSuspendPanelSlide(editor, &editor->rulePanel);
    MoveWidgetToAbsolutePositionAlt(&editor->objectInfoPanel, 0x100, GetEditorToolbarOffset(editor), 8, 4);
    SetAnimationCallback(&editor->objectInfoPanel, 0, gNoCallback);
    PositionEditorPanel_0220421c(editor, gNoCallback);
    HideEditorPanelWithMotion(editor);
    SetAnimationActive(&editor->controls2AC8[19], 0);
    SetAnimationActive(&editor->controls2AC8[20], 0);
    SetAnimationActive(&editor->controls2AC8[21], 0);
    SetAnimationActive(&editor->controls2AC8[22], 0);
    SetAnimationActive(&editor->controls2AC8[2], 0);
    if ((editor->state.current == EDITOR_WIN_GROUP) ||
        (editor->rule != 0)) {
      SetAnimationActive(&editor->controls2AC8[3], 0);
    }
    break;
  case EDITOR_WIN_CONDITION:
  case EDITOR_RULE_ITEM:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    editor->control.flags = (u8)(editor->control.flags | CONTROL_BUSY);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    editor->savedListScroll = (s32)editor->listScroll;
    SetEditorBlendMode1(editor);
    SlideEditorControl_02202ecc(editor, &editor->ruleItemPanel);
    MoveWidgetToAbsolutePositionAlt(&editor->objectInfoPanel, 0x100, GetEditorToolbarOffset(editor), 8, 4);
    SetAnimationCallback(&editor->objectInfoPanel, 0, gNoCallback);
    SetAnimationActive(&editor->sceneControlC84, 0);
    HideEditorPanelWithMotion(editor);
    SetAnimationActive(&editor->controls2AC8[19], 0);
    SetAnimationActive(&editor->controls2AC8[20], 0);
    SetAnimationActive(&editor->controls2AC8[21], 0);
    SetAnimationActive(&editor->controls2AC8[22], 0);
    InvalidateEditorListItems(editor);
    break;
  }
  ResetEditorIdleTimer(editor);
}
