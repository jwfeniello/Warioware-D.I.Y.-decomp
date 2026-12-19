/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorItemList ov019_022036f0_usa_ShowEditorItemList
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define IsObjectRuleSlotUsed target_02030a34
#define DrawObjectRulesText target_021f2d64
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define LoadEditorToolbarTilesTop target_021f72fc
#define SetMicrogameObjectsVisible target_02034430
#define PositionEditorPanel_022041c0 target_022041c0
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
int IsObjectRuleSlotUsed(u8 *game, int object, int rule);
void DrawObjectRulesText(MicrogameEditor *);
void LoadEditorPanelTiles_Surface25C8(MicrogameEditor *, int, int, int row, int rows),
    LoadEditorListTilemap_021f7bf8(MicrogameEditor *), LoadEditorToolbarTilesTop(MicrogameEditor *);
void SetMicrogameObjectsVisible(EditorDisplay *, int visible),
    SetControlVisibility(EditorPanel *, int visible),
    PositionEditorPanel_022041c0(MicrogameEditor *, MemberCallbackRecord onFinish);
}
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define ITEM_LIST_UPDATE_CALLBACK 94
#define LIST_ROWS 18

/* Does nothing unless the selected object has a rule 0. Otherwise runs
 * 021f2d64 (probably draws the object's rule text), loads 18 rows of it
 * from listScroll, hides every page of previewPanel and the objects of
 * ruleDisplay, gives previewPanel onUpdate callback 94 and slides it to
 * y 56. */
extern "C" void ShowEditorItemList(MicrogameEditor *editor) {
  int object = editor->object;
  if (object == -1 || !IsObjectRuleSlotUsed(EDITED_GAME, object, 0))
    return;
  DrawObjectRulesText(editor);
  LoadEditorPanelTiles_Surface25C8(editor, 39, 1, editor->listScroll, LIST_ROWS);
  LoadEditorListTilemap_021f7bf8(editor);
  LoadEditorToolbarTilesTop(editor);
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 0);
  MemberCallbackRecord cb = gMicrogameEditorCallbacks[ITEM_LIST_UPDATE_CALLBACK];
  cb.encodedThisAdjustment -= THIS_ADJUSTMENT;
  *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cb;
  PositionEditorPanel_022041c0(editor, gNoCallback);
  SetControlVisibility(&editor->previewPanel, 1);
}
