/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectToolbar ov019_021fd5b0_usa_RefreshEditorObjectToolbar
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define IsEditedGameComplete target_02206b60
#define gNoCallback target_020bfc00
#define RebuildEditorObjectDrawList target_021fcaf0
#define ShowObjectInfoPanel target_02203568
#define PositionEditorPanel_02204278 target_02204278
#define SetEntryAnimation target_02011960
#define CountActiveMicrogameObjects target_020313b4
#define IsObjectRulesLocked target_02206430
#define IsRuleItemLocked target_02206510
#define IsNewRuleLocked target_022063dc
#define gMicrogameEditorCallbacks target_0220b5e0
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define SetEditorBgMode1 target_022043bc
#define MoveDisplayObjectTo target_0200f084
#define PlayMotionWithCallback target_0200ee5c
#define QueueTileLayerUpload target_020168f8
#define LoadEditorTabBackground target_021f77f8
#define InitStageDisplaySprites target_021f8960
#define UpdateChosenObjectMarker target_021f89e4
#define UpdateObjectSelectorButtons target_021f8a94
#define LoadEditorBackgrounds target_021f168c
#define GetEditorToolbarOffset target_02203634
#define IsObjectRuleSlotUsed target_02030a34
#define IsMicrogameObjectInUse target_02030d0c
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
}
/* Callback `i` of the editor's table, made a member of the scene control
 * at 0x38 (this adjustment stored doubled: 112 = 2 x 0x38). */
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = gMicrogameEditorCallbacks[i];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[];
extern int gEditLock;  /* edit permission (EDIT_SESSION_LESSON in a lesson) */
void SetEditorBgMode1(MicrogameEditor *), RebuildEditorObjectDrawList(MicrogameEditor *),
    ShowObjectInfoPanel(MicrogameEditor *),
    MoveDisplayObjectTo(EditorPanel *, int x, int y, int, int),
    PlayMotionWithCallback(EditorPanel *, int, MemberCallbackRecord),
    PositionEditorPanel_02204278(MicrogameEditor *, MemberCallbackRecord onFinish),
    JumpObjectMotionToForwardEnd(void *), SetControlVisibility(void *, int),
    SetMotionReverse(void *, int), SetEntryAnimation(EditorControl *, int, int),
    QueueTileLayerUpload(u8 *tileGraphic),
    LoadEditorTabBackground(MicrogameEditor *, int), InitStageDisplaySprites(MicrogameEditor *),
    UpdateChosenObjectMarker(MicrogameEditor *),
    UpdateObjectSelectorButtons(MicrogameEditor *, int, int, int, int, int, int),
    LoadEditorBackgrounds(MicrogameEditor *, int);
/* IsEditedGameComplete: probably "the game is complete" (renames file). The
 * lock tests return 1 when the part may NOT be edited. */
int GetEditorToolbarOffset(MicrogameEditor *), IsEditedGameComplete(MicrogameEditor *),
    IsObjectRuleSlotUsed(u8 *game, int object, int rule), CountActiveMicrogameObjects(u8 *game),
    IsObjectRulesLocked(MicrogameEditor *, int object),
    IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item),
    IsNewRuleLocked(MicrogameEditor *), IsMicrogameObjectInUse(u8 *game, int object);
}

#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define TOOLBAR(i) controls2AC8[i]
#define CLOSE_SETUP_CALLBACK 64

/* Sets up the object view for the picked object (chosenObject, -1 for
 * none). Clears the scene control's CONTROL_BUSY, sets input mode 1 and,
 * with `reset`, rebuilds the stage (RebuildEditorObjectDrawList). Shows
 * the tab buttons, the panel of the current tab and objectButtons[0].
 * With an object picked and `refresh`, shows the object info panel
 * (ShowObjectInfoPanel); with none, slides that panel off to the right
 * and clears its callback. With `refresh`, slides the set-up panel down
 * (callback 64 when done) and closes it; with no object, slides it down
 * without a callback.
 *
 * Toolbar with no object: [0], [1] (animation from IsEditedGameComplete),
 * [23]-[25] and the panels 55E8 and 63B0 are active; [4] needs one active
 * object and [5] two. With one: [13]; [3] when it exists (its rule 0 slot
 * is used); [6] / [7] when it exists and its rules are unlocked / locked;
 * [8] (probably add) when it does not exist and [19] (probably remove;
 * animation 2 while the object is in use) when it does, both only while
 * new rules are not locked (in a lesson: while rule 0's first action is
 * not locked). Closes [2], [9], [28] and [29], then redraws the tab
 * background, the overlays, the picked-object marker, the object buttons
 * (`mode`) and the backgrounds, and hides listPanelA. */
extern "C" void RefreshEditorObjectToolbar(MicrogameEditor *editor, int reset,
                                           int refresh, int mode) {
  editor->control.flags &= ~CONTROL_BUSY;
  SetEditorBgMode1(editor);
  int selected = editor->chosenObject != -1;
  int empty = 0;
  if (selected && !IsObjectRuleSlotUsed(EDITED_GAME, editor->chosenObject, 0))
    empty = 1;
  if (reset)
    RebuildEditorObjectDrawList(editor);
  SetControlVisibility(&editor->TOOLBAR(26), 1);
  SetControlVisibility(&editor->TOOLBAR(27), 1);
  SetControlVisibility(&editor->firstTabPanel, editor->tab == 0);
  SetControlVisibility(&editor->objectPanel, editor->tab == 1);
  SetControlVisibility(&editor->objectButtons[0], 1);
  if (selected) {
    if (refresh)
      ShowObjectInfoPanel(editor);
  } else {
    MoveDisplayObjectTo(&editor->objectInfoPanel, 256, GetEditorToolbarOffset(editor), 8, 4);
    PlayMotionWithCallback(&editor->objectInfoPanel, 0, gNoCallback);
  }
  if (refresh) {
    PositionEditorPanel_02204278(editor, cursorCallback(CLOSE_SETUP_CALLBACK));
    JumpObjectMotionToForwardEnd(&editor->previewPanel);
  }
  if (!selected)
    PositionEditorPanel_02204278(editor, gNoCallback);
  SetMotionReverse(&editor->TOOLBAR(0), !selected);
  SetMotionReverse(&editor->TOOLBAR(1), !selected);
  SetEntryAnimation(&editor->TOOLBAR(1), IsEditedGameComplete(editor), 0);
  JumpObjectMotionToForwardEnd(&editor->TOOLBAR(2));
  SetMotionReverse(&editor->TOOLBAR(3), selected && !empty);
  SetMotionReverse(&editor->TOOLBAR(4), !selected && CountActiveMicrogameObjects(EDITED_GAME) >= 1);
  SetMotionReverse(&editor->TOOLBAR(5), !selected && CountActiveMicrogameObjects(EDITED_GAME) >= 2);
  SetMotionReverse(&editor->TOOLBAR(6), selected && !empty &&
                                              !IsObjectRulesLocked(editor, editor->chosenObject));
  SetMotionReverse(&editor->TOOLBAR(7), selected && !empty &&
                                              IsObjectRulesLocked(editor, editor->chosenObject));
  SetMotionReverse(&editor->TOOLBAR(9), 0);
  SetMotionReverse(&editor->TOOLBAR(11), 0);
  SetMotionReverse(&editor->TOOLBAR(12), 0);
  SetMotionReverse(&editor->TOOLBAR(13), selected);
  SetMotionReverse(&editor->TOOLBAR(15), 0);
  SetMotionReverse(&editor->TOOLBAR(16), 0);
  SetMotionReverse(&editor->TOOLBAR(17), 0);
  SetMotionReverse(&editor->TOOLBAR(18), 0);
  SetMotionReverse(&editor->TOOLBAR(20), 0);
  SetMotionReverse(&editor->TOOLBAR(21), 0);
  SetMotionReverse(&editor->TOOLBAR(22), 0);
  SetMotionReverse(&editor->TOOLBAR(23), !selected);
  SetMotionReverse(&editor->TOOLBAR(24), !selected);
  SetMotionReverse(&editor->TOOLBAR(25), !selected);
  if (gEditLock == EDIT_SESSION_LESSON && selected) {
    SetMotionReverse(&editor->TOOLBAR(8),
                       selected && empty &&
                           !IsRuleItemLocked(editor, editor->chosenObject, 0, EDITOR_FIRST_ACTION_ITEM));
    SetMotionReverse(&editor->TOOLBAR(19),
                       selected && !empty &&
                           !IsRuleItemLocked(editor, editor->chosenObject, 0, EDITOR_FIRST_ACTION_ITEM));
  } else {
    SetMotionReverse(&editor->TOOLBAR(8), selected && empty && !IsNewRuleLocked(editor));
    SetMotionReverse(&editor->TOOLBAR(19), selected && !empty && !IsNewRuleLocked(editor));
  }
  JumpObjectMotionToForwardEnd(&editor->TOOLBAR(28));
  JumpObjectMotionToForwardEnd(&editor->TOOLBAR(29));
  SetMotionReverse(&editor->panel55E8, !selected);
  SetMotionReverse(&editor->panel63B0, !selected);
  if (selected && !empty)
    SetEntryAnimation(&editor->TOOLBAR(19), 0,
                      IsMicrogameObjectInUse(EDITED_GAME, editor->chosenObject) ? 2 : 0);
  if (selected)
    JumpObjectMotionToForwardEnd(&editor->TOOLBAR(9));
  QueueTileLayerUpload(editor->tileGraphics[0]);
  LoadEditorTabBackground(editor, !selected);
  InitStageDisplaySprites(editor);
  UpdateChosenObjectMarker(editor);
  UpdateObjectSelectorButtons(editor, mode, 0, 1, 1, 1, 0);
  LoadEditorBackgrounds(editor, editor->state.current == EDITOR_TOP);
  SetControlVisibility(&editor->listPanelA, 0);
}
