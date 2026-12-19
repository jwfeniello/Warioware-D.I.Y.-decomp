/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRuleTextPage ov019_02203818_usa_PositionEditorList
#define SetControlVisibility target_0200ea20
#define CountRuleConditions target_0202dde8
#define gSaveManagerHigh target_021cad24
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define IsObjectRuleSlotUsed target_02030a34
#define LoadEditorRowTilesNext target_021f7370
#define DrawEditedRuleText target_021f1b0c
#define ClampInt_021e93b8 target_021e93b8
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define SetMicrogameObjectsVisible target_02034430
#define PositionEditorPanel_02204164 target_02204164
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
int IsObjectRuleSlotUsed(u8 *game, int object, int rule);
int CountRuleConditions(SavedRule *);  /* the rule's conditions */
void LoadEditorRowTilesNext(MicrogameEditor *), DrawEditedRuleText(MicrogameEditor *, int, int rows, int),
    ClampInt_021e93b8(int *, int min, int max);
void LoadEditorPanelTiles_Surface25C8(MicrogameEditor *, int, int, int row, int rows),
    LoadEditorListTilemap_021f7bf8(MicrogameEditor *);
void SetMicrogameObjectsVisible(EditorDisplay *, int visible),
    SetControlVisibility(EditorPanel *, int visible),
    PositionEditorPanel_02204164(MicrogameEditor *, MemberCallbackRecord onFinish);
}
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define RULE_TEXT_UPDATE_CALLBACK 92
#define LIST_ROWS 18
#define ROWS_PER_ITEM 3

/* Shows the rule text page (panel117F0) in previewPanel. In
 * EDITOR_OBJECT_RULE it does nothing for an unused rule. Draws the rule
 * (021f1b0c, 11 or 18 rows) and, outside EDITOR_OBJECT_RULE, scrolls it
 * so the edited condition or action is in view: three rows an item, the
 * actions 5 rows below the last condition, clamped to the list. Moves
 * panel117F0 and panel11A38 up by that row, loads 18 rows from it, hides
 * the other pages and the objects of ruleDisplay, slides previewPanel to
 * y 0 with onUpdate callback 92 and sets imageF4 on control118C8 and
 * control11B10. */
extern "C" void ShowRuleTextPage(MicrogameEditor *editor) {
  LoadEditorRowTilesNext(editor);
  if (editor->state.current == EDITOR_OBJECT_RULE &&
      !IsObjectRuleSlotUsed(EDITED_GAME, editor->object, editor->rule))
    return;
  DrawEditedRuleText(editor, editor->state.current == EDITOR_OBJECT_RULE ? 11 : 18, 21, 0);
  int row = 0;
  if (editor->state.current != EDITOR_OBJECT_RULE) {
    if (editor->editingCondition)
      row = editor->conditionIndex * ROWS_PER_ITEM - 9;
    else if (!CountRuleConditions(&editor->editingRule))
      row = editor->actionIndex * ROWS_PER_ITEM - 9;
    else
      row = (editor->actionIndex + CountRuleConditions(&editor->editingRule)) *
                ROWS_PER_ITEM - 4;
    ClampInt_021e93b8(&row, 0, editor->listRows - LIST_ROWS);
  }
  editor->panel117F0.originY = -row * 8;
  editor->panel11A38.originY = -row * 8;
  LoadEditorPanelTiles_Surface25C8(editor, 39, 1, row, LIST_ROWS);
  LoadEditorListTilemap_021f7bf8(editor);
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 1);
  MemberCallbackRecord cb = gMicrogameEditorCallbacks[RULE_TEXT_UPDATE_CALLBACK];
  cb.encodedThisAdjustment -= THIS_ADJUSTMENT;
  *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cb;
  PositionEditorPanel_02204164(editor, gNoCallback);
  editor->control118C8.imageF4 = 1;
  editor->control11B10.imageF4 = 1;
}
