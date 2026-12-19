/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorSetupConfirmation ov019_02202038_usa_LoadEditorRecordTimeline
#define SetControlVisibility target_0200ea20
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define ClampInt_021e93b8 target_021e93b8
#define DrawEditedRuleText target_021f1b0c
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define LoadEditorTimelineTilemapA_021f82e4 target_021f82e4
#define SetEntryAnimation target_02011960
#define LoadEditorTimelineTilemapB_021f8378 target_021f8378
#define OpenEditorSetupConfirmation_data_0220ddb0 target_0220ddb0
#define DrawWinGroupText target_021f33e4
#define OpenEditorSetupConfirmation_data_0220dcb0 target_0220dcb0
#define QueueTileLayerUpload target_020168f8
#define PlaceEditorListPanels target_021fbc8c
#define ShowSlidingEditorControl_022033b4 target_022033b4
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
#include "wwdiy/microgame_editor.h"
/* EditorControl.inputFlags bit 0 (CONTROL_ENABLED) as a bit-field. */
struct Flag {
  unsigned char enabled : 1;
};
extern "C" {
extern u8 gMessageBank;
/* Two layout tables (EditorButtonLayout, 0x40 bytes an entry); the
 * relocations name these two symbols. */
extern u8 OpenEditorSetupConfirmation_data_0220dcb0;
extern u8 OpenEditorSetupConfirmation_data_0220ddb0;
extern int gEditLock;  /* edit permission: 1 nothing may be edited */
int GetMessageString(u8 *, int);
int SetControlVisibility(EditorControl *, int);
int SetEntryAnimation(EditorControl *, int, int);
int QueueTileLayerUpload(u8 *tileGraphic);
/* Probably CountRuleConditions (renames file). */
int target_0202dde8(SavedRule *);
int DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text);
int ClampInt_021e93b8(int *value, int low, int high);
/* Probably draw the rows of the rule-item list / the win-condition list. */
int DrawEditedRuleText(MicrogameEditor *, int, int rows, int);
int DrawWinGroupText(MicrogameEditor *, int, int rows, int);
int LoadEditorPanelTiles_Surface25A0(MicrogameEditor *, int, int, int row, int rows);
int LoadEditorTimelineTilemapA_021f82e4(MicrogameEditor *);
int LoadEditorTimelineTilemapB_021f8378(MicrogameEditor *);
int PlaceEditorListPanels(MicrogameEditor *, int, int);
int ShowSlidingEditorControl_022033b4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal);
/* Probably IsRuleItemLocked / IsWinConditionsLocked (renames file). */
int target_02206510(MicrogameEditor *, int object, int rule, int item);
int target_02206698(MicrogameEditor *);
}

#define EDIT_SESSION_LOCKED 1
#define TOOLBAR(i) controls2AC8[i]
/* The two row markers of the list (confirmRowMarkers), placed by originY. */
#define ROW_MARKER_A confirmRowMarkers[0]
#define ROW_MARKER_B confirmRowMarkers[1]
/* The layout y of toolbar [15], [16] and [17]. */
#define TOOLBAR15_LAYOUT_Y (*(s16 *)((u8 *)&OpenEditorSetupConfirmation_data_0220dcb0 + 0xC4))
#define TOOLBAR16_LAYOUT_Y (*(s16 *)((u8 *)&OpenEditorSetupConfirmation_data_0220ddb0 + 4))
#define TOOLBAR17_LAYOUT_Y (*(s16 *)((u8 *)&OpenEditorSetupConfirmation_data_0220ddb0 + 0x44))
/* List rows: 3 tile rows per item; 17 rows shown, 14 when the toolbar
 * moves up. */
#define LIST_ROWS 0x11
#define SHORT_LIST_ROWS 0xE
/* How far toolbar [15]-[17] move up for a new rule or item. */
#define TOOLBAR_RAISE 0x15

/* Opens the confirmation of a set-up: state 12 (probably a new rule),
 * EDITOR_EDIT_CONDITION, EDITOR_EDIT_ACTION or EDITOR_EDIT_WIN_CONDITION.
 * Restores the area from savedArea and draws the state's title prompt on
 * images[1]. Toolbar [3], [6], [8]-[12] lose CONTROL_ENABLED; [15]-[17]
 * go back to their layout y and are enabled ([17] with animation 0, 3 or
 * 6 by state; not in state 12); [18] is enabled unless nothing may be
 * edited or the item (win conditions) is locked. For a new rule or item
 * not in the last slot (5), [15]-[17] move 21 pixels up. Draws the item
 * list and scrolls it to show the edited item (14 rows when the toolbar
 * moved, else 17), places the two row markers (both in state 12, at
 * actionIndex; one otherwise) or hides them, slides confirmPanel in and
 * refreshes the list scroll controls. */
extern "C" void OpenEditorSetupConfirmation(MicrogameEditor *editor, s32 refresh) {
  s16 layoutY15;
  s16 layoutY16;
  s16 layoutY17;
  s32 titleState;
  s32 markerState;
  s32 toolbarState;
  s32 listState;
  u8 ruleEditable;
  int enableModeControl;
  u8 actionEditable;
  u8 conditionEditable;

  editor->areaLeft =
      (s16)editor->savedArea[0];
  editor->areaTop =
      (s16)editor->savedArea[1];
  editor->areaRight =
      (s16)editor->savedArea[2];
  editor->areaBottom =
      (s16)editor->savedArea[3];
  titleState = editor->state.current;
  switch (titleState) {
  case EDITOR_START_CONFIRM:
    DrawPromptTextLayer(editor, editor->images[1],
                    GetMessageString(&gMessageBank, 0x14008E));
    break;
  case EDITOR_EDIT_CONDITION:
    DrawPromptTextLayer(editor, editor->images[1],
                    GetMessageString(&gMessageBank, 0x140079));
    break;
  case EDITOR_EDIT_ACTION:
    DrawPromptTextLayer(editor, editor->images[1],
                    GetMessageString(&gMessageBank, 0x140058));
    break;
  case EDITOR_EDIT_WIN_CONDITION:
    DrawPromptTextLayer(editor, editor->images[1],
                    GetMessageString(&gMessageBank, 0x140099));
    break;
  }
  editor->TOOLBAR(3).inputFlags = (u8)(editor->TOOLBAR(3).inputFlags & ~CONTROL_ENABLED);
  editor->TOOLBAR(6).inputFlags = (u8)(editor->TOOLBAR(6).inputFlags & ~CONTROL_ENABLED);
  editor->TOOLBAR(8).inputFlags = (u8)(editor->TOOLBAR(8).inputFlags & ~CONTROL_ENABLED);
  editor->TOOLBAR(9).inputFlags = (u8)(editor->TOOLBAR(9).inputFlags & ~CONTROL_ENABLED);
  editor->TOOLBAR(10).inputFlags = (u8)(editor->TOOLBAR(10).inputFlags & ~CONTROL_ENABLED);
  editor->TOOLBAR(11).inputFlags = (u8)(editor->TOOLBAR(11).inputFlags & ~CONTROL_ENABLED);
  editor->TOOLBAR(12).inputFlags = (u8)(editor->TOOLBAR(12).inputFlags & ~CONTROL_ENABLED);
  layoutY15 = TOOLBAR15_LAYOUT_Y;
  editor->TOOLBAR(15).y = layoutY15;
  layoutY16 = TOOLBAR16_LAYOUT_Y;
  editor->TOOLBAR(16).y = layoutY16;
  layoutY17 = TOOLBAR17_LAYOUT_Y;
  editor->TOOLBAR(17).y = layoutY17;
  toolbarState = editor->state.current;
  switch (toolbarState) {
  case EDITOR_START_CONFIRM:
    ((Flag *)&editor->TOOLBAR(15).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(16).inputFlags)->enabled = 1;
    ruleEditable = gEditLock != EDIT_SESSION_LOCKED;
    if (ruleEditable != 0) {
      ruleEditable =
          target_02206510(
              editor, editor->object,
              editor->rule,
              editor->item) == 0;
    }
    editor->TOOLBAR(18).inputFlags =
        (u8)((editor->TOOLBAR(18).inputFlags & ~1) | (ruleEditable & 1));
    break;
  case EDITOR_EDIT_CONDITION:
    ((Flag *)&editor->TOOLBAR(15).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(16).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(17).inputFlags)->enabled = 1;
    conditionEditable = gEditLock != EDIT_SESSION_LOCKED;
    if (conditionEditable != 0) {
      conditionEditable =
          target_02206510(
              editor, editor->object,
              editor->rule,
              editor->item) == 0;
    }
    editor->TOOLBAR(18).inputFlags =
        (u8)((editor->TOOLBAR(18).inputFlags & ~1) | (conditionEditable & 1));
    SetEntryAnimation(&editor->TOOLBAR(17), 0, 0);
    if ((editor->newRule == 0) &&
        (editor->newItem == 0)) {

    } else if (editor->conditionIndex != 5) {
      editor->TOOLBAR(15).y = (s16)(editor->TOOLBAR(15).y - TOOLBAR_RAISE);
      editor->TOOLBAR(16).y = (s16)(editor->TOOLBAR(16).y - TOOLBAR_RAISE);
      editor->TOOLBAR(17).y = (s16)(editor->TOOLBAR(17).y - TOOLBAR_RAISE);
    }
    break;
  case EDITOR_EDIT_ACTION:
    ((Flag *)&editor->TOOLBAR(15).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(16).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(17).inputFlags)->enabled = 1;
    actionEditable = gEditLock != EDIT_SESSION_LOCKED;
    if (actionEditable != 0) {
      actionEditable =
          target_02206510(
              editor, editor->object,
              editor->rule,
              editor->item) == 0;
    }
    editor->TOOLBAR(18).inputFlags =
        (u8)((editor->TOOLBAR(18).inputFlags & ~1) | (actionEditable & 1));
    editor->TOOLBAR(15).y = layoutY15;
    editor->TOOLBAR(16).y = layoutY16;
    editor->TOOLBAR(17).y = layoutY17;
    SetEntryAnimation(&editor->TOOLBAR(17), 0, 3);
    if ((editor->newRule == 0) &&
        (editor->newItem == 0)) {

    } else if (editor->actionIndex != 5) {
      editor->TOOLBAR(15).y = (s16)(editor->TOOLBAR(15).y - TOOLBAR_RAISE);
      editor->TOOLBAR(16).y = (s16)(editor->TOOLBAR(16).y - TOOLBAR_RAISE);
      editor->TOOLBAR(17).y = (s16)(editor->TOOLBAR(17).y - TOOLBAR_RAISE);
    }
    break;
  case EDITOR_EDIT_WIN_CONDITION:
    ((Flag *)&editor->TOOLBAR(15).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(16).inputFlags)->enabled = 1;
    ((Flag *)&editor->TOOLBAR(17).inputFlags)->enabled = 1;

    ((Flag *)&editor->TOOLBAR(18).inputFlags)->enabled =
        (gEditLock != EDIT_SESSION_LOCKED) && (target_02206698(editor) == 0);
    SetEntryAnimation(&editor->TOOLBAR(17), 0, 6);
    if ((editor->newRule == 0) &&
        (editor->newItem == 0)) {

    } else if (editor->conditionIndex != 5) {
      editor->TOOLBAR(15).y = (s16)(editor->TOOLBAR(15).y - TOOLBAR_RAISE);
      editor->TOOLBAR(16).y = (s16)(editor->TOOLBAR(16).y - TOOLBAR_RAISE);
      editor->TOOLBAR(17).y = (s16)(editor->TOOLBAR(17).y - TOOLBAR_RAISE);
    }
    break;
  }
  listState = editor->state.current;
  switch (listState) {
  case EDITOR_START_CONFIRM:
    DrawEditedRuleText(editor, 0, LIST_ROWS, 0);
    LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                    editor->listScroll,
                    LIST_ROWS);
    LoadEditorTimelineTilemapA_021f82e4(editor);
    break;
  case EDITOR_EDIT_CONDITION:
    if ((editor->newRule == 0) &&
        (editor->newItem == 0)) {
      goto fullConditionList;
    }
    if ((s32)editor->conditionIndex < 5) {
      DrawEditedRuleText(editor, 0, SHORT_LIST_ROWS, 0);
      editor->listScroll =
          (s32)((editor->conditionIndex * 3) - 5);
      ClampInt_021e93b8(&editor->listScroll, 0,
                      editor->listRows - SHORT_LIST_ROWS);
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                      editor->listScroll,
                      SHORT_LIST_ROWS);
      LoadEditorTimelineTilemapB_021f8378(editor);
    } else {
    fullConditionList:
      DrawEditedRuleText(editor, 0, LIST_ROWS, 0);
      editor->listScroll =
          (s32)((editor->conditionIndex * 3) - 8);
      ClampInt_021e93b8(&editor->listScroll, 0,
                      editor->listRows -
                          LIST_ROWS);
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                      editor->listScroll,
                      LIST_ROWS);
      LoadEditorTimelineTilemapA_021f82e4(editor);
    }
    break;
  case EDITOR_EDIT_ACTION:
    if ((editor->newRule == 0) &&
        (editor->newItem == 0)) {
      goto fullActionList;
    }
    if ((s32)editor->actionIndex < 5) {
      DrawEditedRuleText(editor, 0, SHORT_LIST_ROWS, 0);
      editor->listScroll =
          (s32)((editor->actionIndex +
                 target_0202dde8(&editor->editingRule)) *
                3);
      ClampInt_021e93b8(&editor->listScroll, 0,
                      editor->listRows - SHORT_LIST_ROWS);
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                      editor->listScroll,
                      SHORT_LIST_ROWS);
      LoadEditorTimelineTilemapB_021f8378(editor);
    } else {
    fullActionList:
      DrawEditedRuleText(editor, 0, LIST_ROWS, 0);
      editor->listScroll =
          (s32)(((editor->actionIndex +
                  target_0202dde8(&editor->editingRule)) *
                 3) -
                3);
      ClampInt_021e93b8(&editor->listScroll, 0,
                      editor->listRows -
                          LIST_ROWS);
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                      editor->listScroll,
                      LIST_ROWS);
      LoadEditorTimelineTilemapA_021f82e4(editor);
    }
    break;
  case EDITOR_EDIT_WIN_CONDITION:
    if ((editor->newRule == 0) &&
        (editor->newItem == 0)) {
      goto fullWinConditionList;
    }
    if ((s32)editor->conditionIndex < 5) {
      DrawWinGroupText(editor, 0, SHORT_LIST_ROWS, 0);
      editor->listScroll =
          (s32)((editor->conditionIndex + 1) * 3);
      ClampInt_021e93b8(&editor->listScroll, 0,
                      editor->listRows - SHORT_LIST_ROWS);
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                      editor->listScroll,
                      SHORT_LIST_ROWS);
      LoadEditorTimelineTilemapB_021f8378(editor);
    } else {
    fullWinConditionList:
      DrawWinGroupText(editor, 0, LIST_ROWS, 0);
      editor->listScroll =
          (s32)(editor->conditionIndex * 3);
      ClampInt_021e93b8(&editor->listScroll, 0,
                      editor->listRows -
                          LIST_ROWS);
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1,
                      editor->listScroll,
                      LIST_ROWS);
      LoadEditorTimelineTilemapA_021f82e4(editor);
    }
    break;
  }
  editor->listScrollTarget =
      (s32)editor->listScroll;
  markerState = editor->state.current;
  switch (markerState) {
  case EDITOR_START_CONFIRM:
    SetControlVisibility(&editor->ROW_MARKER_A, 1);
    editor->ROW_MARKER_A.originY =
        (s16)((((editor->actionIndex - 1) *
                3) -
               1) *
              8);
    SetControlVisibility(&editor->ROW_MARKER_B, 1);
    editor->ROW_MARKER_B.originY =
        (s16)(((editor->actionIndex * 3) -
               1) *
              8);
    break;
  case EDITOR_EDIT_CONDITION:
    SetControlVisibility(&editor->ROW_MARKER_A, 1);
    editor->ROW_MARKER_A.originY =
        (s16)(((editor->conditionIndex * 3) + 1) *
              8);
    SetControlVisibility(&editor->ROW_MARKER_B, 0);
    break;
  case EDITOR_EDIT_ACTION:
    SetControlVisibility(&editor->ROW_MARKER_A, 1);
    editor->ROW_MARKER_A.originY =
        (s16)((((editor->actionIndex +
                 target_0202dde8(&editor->editingRule) + 1) *
                3) +
               3) *
              8);
    SetControlVisibility(&editor->ROW_MARKER_B, 0);
    break;
  case EDITOR_EDIT_WIN_CONDITION:
    SetControlVisibility(&editor->ROW_MARKER_A, 1);
    editor->ROW_MARKER_A.originY =
        (s16)(((editor->conditionIndex * 3) - 1) *
              8);
    SetControlVisibility(&editor->ROW_MARKER_B, 0);
    break;
  default:
    SetControlVisibility(&editor->ROW_MARKER_A, 0);
    SetControlVisibility(&editor->ROW_MARKER_B, 0);
    break;
  }
  ShowSlidingEditorControl_022033b4(editor, &editor->confirmPanel, refresh, 1);
  QueueTileLayerUpload(editor->tileGraphics[1]);
  PlaceEditorListPanels(editor, 0, 0);
}
