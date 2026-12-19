/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWinGroupTextPage ov019_02203fc4_usa_PositionEditorSelectionList
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define IsWinConditionGroupUsed target_02030ad8
#define DrawWinGroupText target_021f33e4
#define ClampInt_021e93b8 target_021e93b8
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define SetMicrogameObjectsVisible target_02034430
#define PositionEditorPanel_02204164 target_02204164
#define ShowRuleTextPage target_02203818
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
int IsWinConditionGroupUsed(u8 *game, int group);
void DrawWinGroupText(MicrogameEditor *, int, int rows, int), ClampInt_021e93b8(int *, int min, int max),
    LoadEditorRowTilesOffset30(MicrogameEditor *);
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
#define WIN_TEXT_UPDATE_CALLBACK 171
#define LIST_ROWS 18
#define ROWS_PER_ITEM 3

/* The win-condition counterpart of ShowRuleTextPage. In EDITOR_WIN_GROUP
 * it does nothing for an unused group. Draws the group's text (021f33e4,
 * probably) and, outside EDITOR_WIN_GROUP, scrolls it so the edited win
 * condition is in view (three rows each, clamped). Moves panel117F0 and
 * panel11A38 up by that row, loads 18 rows, hides the other pages and the
 * objects of ruleDisplay, shows panel117F0 and slides previewPanel to y 0
 * with onUpdate callback 171. */
extern "C" void ShowWinGroupTextPage(MicrogameEditor *editor) {
  if (editor->state.current == EDITOR_WIN_GROUP &&
      !IsWinConditionGroupUsed(EDITED_GAME,
                       editor->rule))
    return;
  DrawWinGroupText(editor, 18, 21, 0);
  int row = 0;
  if (editor->state.current != EDITOR_WIN_GROUP) {
    row = editor->conditionIndex * ROWS_PER_ITEM - 11;
    ClampInt_021e93b8(&row, 0, editor->listRows - LIST_ROWS);
  }
  editor->panel117F0.originY = -row * 8;
  editor->panel11A38.originY = -row * 8;
  LoadEditorPanelTiles_Surface25C8(editor, 39, 1, row, LIST_ROWS);
  LoadEditorListTilemap_021f7bf8(editor);
  if (editor->state.current == EDITOR_WIN_GROUP)
    LoadEditorRowTilesOffset30(editor);
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 1);
  PositionEditorPanel_02204164(editor, gNoCallback);
  MemberCallbackRecord cb = gMicrogameEditorCallbacks[WIN_TEXT_UPDATE_CALLBACK];
  cb.encodedThisAdjustment -= THIS_ADJUSTMENT;
  *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cb;
  SetControlVisibility(&editor->previewPanel, 1);
}
