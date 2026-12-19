/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveEditorScriptEntry ov019_021e94c8_usa_RemoveEditorScriptEntry
#define LoadEditingRule target_021fd4e8
#define gNoCallback target_020bfc00
#define PositionEditorPanel_02204278 target_02204278
#define ClampInt_021e93b8 target_021e93b8
#define PlaceEditorListPanels target_021fbc8c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define PlaceDisplayObjectAt target_0200ef78
#define gSaveManagerHigh target_021cad24
#define PlaySoundEffect target_02005ba4
#define DrawObjectRuleList target_021f6a54
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorRecordButtons target_021fae68
#define DrawWinConditionGroupList target_021f7188
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshWinGroupToolbar target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define SetEditorPanelInputDisabled target_021e31d0
#define ClearAllObjectRules target_0203064c
#define SetMotionReverse target_0200ee2c
#define RemoveRuleCondition target_0202dc20
#define RemoveRuleAction target_0202dd00
#define ClearWinConditionGroup target_02030708
#define ClearObjectRule target_02030520
#define RemoveWinCondition target_02030784
#define RefreshEditorObjectToolbar target_021fd5b0
#define DrawEditedRuleText target_021f1b0c
#define DrawWinGroupText target_021f33e4
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
#include "wwdiy/microgame_editor.h"
struct Parent;
typedef void (Parent::*Callback)();
extern "C" {
extern Callback gNoCallback;  /* the empty callback */
extern u8 gSaveManagerHigh[];
void PlaySoundEffect(void *, int), PositionEditorPanel_02204278(MicrogameEditor *, Callback);
void LoadEditingRule(MicrogameEditor *);
void DrawObjectRuleList(MicrogameEditor *);
void LoadEditorModePanelTilemapA(MicrogameEditor *);
void RefreshObjectSlotEditButtons(MicrogameEditor *);
void RefreshEditorRecordButtons(MicrogameEditor *);
void DrawWinConditionGroupList(MicrogameEditor *);
void LoadEditorMenuRowsTilemap(MicrogameEditor *);
void RefreshWinGroupToolbar(MicrogameEditor *);
void RefreshEditorListEntryButtons(MicrogameEditor *);
void SetEditorPanelInputDisabled(MicrogameEditor *, int);
void ClearAllObjectRules(u8 *game, int object);
void SetMotionReverse(EditorControl *, int);
void RemoveRuleCondition(u8 *rule, int condition);
void RemoveRuleAction(u8 *rule, int action);
void ClearWinConditionGroup(u8 *game, int group);
void ClearObjectRule(u8 *game, int object, int rule);
void ClampInt_021e93b8(int *, int, int);
void PlaceEditorListPanels(MicrogameEditor *, int, int);
void RemoveWinCondition(u8 *game, int group, int condition);
void RefreshEditorObjectToolbar(MicrogameEditor *, int, int, int);
void DrawEditedRuleText(MicrogameEditor *, int, int, int);  /* probably draws the rule-item list */
void DrawWinGroupText(MicrogameEditor *, int, int, int);  /* probably draws the win-condition list */
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *, int, int, int, int);
void PlaceDisplayObjectAt(EditorControl *, EditorControl *);
}

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame); addressed
 * from data_021cad24 as in the retail relocations. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define ITEM_CURSOR ruleItemButtons[12]
/* The selected item, read through a volatile pointer: the plain field
 * compiles differently. */
#define VOLATILE_ITEM (*(volatile int *)&editor->item)

/* Runs when an erase is confirmed: enables the panel input, plays sound 36
 * and erases what the state points at, then reloads the editing copies
 * (LoadEditingRule) and redraws:
 *   EDITOR_TOP: all rules of the selected object;
 *   EDITOR_OBJECT_RULE: the selected rule;
 *   EDITOR_RULE_ITEM: the selected condition or action of that rule;
 *   EDITOR_WIN_GROUP: the selected win-condition group;
 *   EDITOR_WIN_CONDITION: one condition of that group.
 * For the two item lists the list is redrawn with its scroll kept
 * (clamped to the new length), the visible rows are reloaded and the item
 * cursor is moved back to the selected item. */
extern "C" void RemoveEditorScriptEntry(MicrogameEditor *editor) {
  s32 state;

  s32 visibleRows;
  s32 visibleRows2;

  SetEditorPanelInputDisabled(editor, 0);
  PlaySoundEffect(editor->soundEffects, 36);
  state = editor->state.current;
  switch (state) {
  case EDITOR_TOP:
    ClearAllObjectRules(EDITED_GAME, editor->object);
    PositionEditorPanel_02204278(editor, gNoCallback);
    RefreshEditorObjectToolbar(editor, 1, 0, 0);
    return;
  case EDITOR_OBJECT_RULE:
    ClearObjectRule(EDITED_GAME, editor->object, editor->rule);
    LoadEditingRule(editor);
    PositionEditorPanel_02204278(editor, gNoCallback);
    SetMotionReverse(&editor->controls2AC8[3], 0);
    DrawObjectRuleList(editor);
    LoadEditorModePanelTilemapA(editor);
    RefreshObjectSlotEditButtons(editor);
    return;
  case EDITOR_RULE_ITEM: {
    u8 *selected = (u8 *)&((SavedObjectRules *)(EDITED_GAME + GAME_RULES))[editor->object]
                       .rules[editor->rule];
    if (VOLATILE_ITEM < EDITOR_FIRST_ACTION_ITEM) {
      RemoveRuleCondition(selected, editor->item);
    } else {
      RemoveRuleAction(selected, editor->item - EDITOR_FIRST_ACTION_ITEM);
    }
  }
    LoadEditingRule(editor);
    editor->savedListScroll = editor->listScrollTarget;
    DrawEditedRuleText(editor, 0, 0x11, 1);
    editor->listScrollTarget = editor->savedListScroll;
    ClampInt_021e93b8(&editor->listScrollTarget, 0,
                      editor->listRows - (editor->listRowOffset + editor->listVisibleRows));
    editor->listScroll = editor->listScrollTarget;
    visibleRows = editor->listVisibleRows;
    if (visibleRows != 0) {
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset,
                                       visibleRows);
    }
    editor->ruleItemPanel.originY = (s16)((0 - editor->listScroll) * 8);
    PlaceDisplayObjectAt(&editor->ITEM_CURSOR, &editor->ruleItemButtons[editor->item]);
    RefreshEditorRecordButtons(editor);
    PlaceEditorListPanels(editor, 0, 0);
    return;
  case EDITOR_WIN_GROUP:
    ClearWinConditionGroup(EDITED_GAME, editor->rule);
    LoadEditingRule(editor);
    PositionEditorPanel_02204278(editor, gNoCallback);
    DrawWinConditionGroupList(editor);
    LoadEditorMenuRowsTilemap(editor);
    RefreshWinGroupToolbar(editor);
    return;
  case EDITOR_WIN_CONDITION:
    RemoveWinCondition(EDITED_GAME, editor->rule, editor->item);
    LoadEditingRule(editor);
    editor->savedListScroll = editor->listScrollTarget;
    DrawWinGroupText(editor, 0, 0x11, 1);
    editor->listScrollTarget = editor->savedListScroll;
    ClampInt_021e93b8(&editor->listScrollTarget, 0,
                      editor->listRows - (editor->listRowOffset + editor->listVisibleRows));
    editor->listScroll = editor->listScrollTarget;
    visibleRows2 = editor->listVisibleRows;
    if (visibleRows2 != 0) {
      LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset,
                                       visibleRows2);
    }
    editor->ruleItemPanel.originY = (s16)((0 - editor->listScroll) * 8);
    PlaceDisplayObjectAt(&editor->ITEM_CURSOR, &editor->ruleItemButtons[editor->item]);
    RefreshEditorListEntryButtons(editor);
    PlaceEditorListPanels(editor, 0, 0);
    return;
  }
}
