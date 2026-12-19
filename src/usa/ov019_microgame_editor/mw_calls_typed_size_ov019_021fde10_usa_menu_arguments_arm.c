/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorListPanel ov019_021fde10_usa_menu_arguments
#define SetMotionReverse target_0200ee2c
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define ShowSlidingEditorControl_022033b4 target_022033b4
#define GetEditorToolbarOffset target_02203634
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define JumpObjectMotionToEnd target_0200e360
#define PlaySoundIfEnabled target_02005b84
#define PlayMotionWithCallback target_0200ee5c
#define PlaceDisplayObjectAt target_0200ef78
#define MoveDisplayObjectTo target_0200f084
#define DrawEditedRuleText target_021f1b0c
#define DrawWinGroupText target_021f33e4
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorTimelineTilemapA_021f82e4 target_021f82e4
#define RefreshEditorRecordButtons target_021fae68
#define SlideEditorListPanels target_021fbc8c
#define RefreshEditorListEntryButtons target_021fd060
#define PositionEditorPanel_0220421c target_0220421c
#define SetEditorInputMode1 target_022043bc
#define SetEditorInputMode2 target_02204418
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;  /* the empty callback */
extern s32 gMessageBank;
s16 GetEditorToolbarOffset(MicrogameEditor *);
s32 IsSaveFlag2ClearOrEditLocked(void);
s8 *GetMessageString(s32 *bank, s32 id);
u32 JumpObjectMotionToEnd(EditorControl *);
void PlaySoundIfEnabled(u8 *sound, s32 id);
void SetMotionReverse(EditorControl *, s32 active);
void PlayMotionWithCallback(EditorPanel *, s32, EditorCallback);
void PlaceDisplayObjectAt(EditorControl *, EditorControl *);
void MoveDisplayObjectTo(EditorPanel *, s32 x, s32 y, u32, u8);
void DrawPromptTextLayer(MicrogameEditor *, u8 *image, s32 text);
/* Probably draw the rows of the rule-item list / the win-condition list. */
s32 DrawEditedRuleText(MicrogameEditor *, s32, s32, s32);
void DrawWinGroupText(MicrogameEditor *, s32, s32, s32);
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *, s32, s32, s32 row, s32 rows);
void LoadEditorTimelineTilemapA_021f82e4(void *);
void RefreshEditorRecordButtons(MicrogameEditor *);
void SlideEditorListPanels(MicrogameEditor *, s32, s32);
void RefreshEditorListEntryButtons(MicrogameEditor *);
void ShowSlidingEditorControl_022033b4(MicrogameEditor *, EditorPanel *, s32 reverse, s32 horizontal);
void PositionEditorPanel_0220421c(MicrogameEditor *, EditorCallback onFinish);
void SetEditorInputMode1(void *);
void SetEditorInputMode2(void *);

#define TOOLBAR(i) controls2AC8[i]
#define ITEM_CURSOR ruleItemButtons[12]
#define RULE_ITEMS_TITLE 0x14008C
#define WIN_CONDITIONS_TITLE 0x14008D
#define LIST_ROWS 0x11
#define ITEM_LIST_SOUND 0x16B

/* Opens the list of a rule's items (EDITOR_RULE_ITEM) or of a win-condition
 * group's conditions (EDITOR_WIN_CONDITION). Sets the scene control's
 * CONTROL_BUSY, slides the object info panel off to the right and the
 * set-up panel up (no callbacks), and draws the title prompt (message
 * 0x14008C or 0x14008D) on images[1]. Toolbar: [11] active; [2], [3], [9]
 * and [15]-[18] inactive. Draws the 17 rows of the list, scrolls it to
 * savedListScroll and loads its tiles, slides ruleItemPanel in (input
 * mode 1, with `reverse` as the direction) or, with reverse 0, from above
 * (input mode 2). Refreshes the toolbar for the item and puts the item
 * cursor on the selected item. Plays sound 0x16B on sound29E8 for a rule
 * when the scene is enabled. */
void OpenEditorListPanel(MicrogameEditor *editor, s32 reverse) {
    s16 offset;

    editor->control.flags |= CONTROL_BUSY;
    offset = GetEditorToolbarOffset(editor);
    MoveDisplayObjectTo(&editor->objectInfoPanel, 0x100, (s32) offset, 8U, 4);
    PlayMotionWithCallback(&editor->objectInfoPanel, 0, gNoCallback);
    PositionEditorPanel_0220421c(editor, gNoCallback);
    switch (editor->state.current) {
    case EDITOR_RULE_ITEM:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, RULE_ITEMS_TITLE));
        break;
    case EDITOR_WIN_CONDITION:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, WIN_CONDITIONS_TITLE));
        break;
    }
    SetMotionReverse(&editor->TOOLBAR(2), 0);
    SetMotionReverse(&editor->TOOLBAR(3), 0);
    SetMotionReverse(&editor->TOOLBAR(9), 0);
    SetMotionReverse(&editor->TOOLBAR(11), 1);
    SetMotionReverse(&editor->TOOLBAR(15), 0);
    SetMotionReverse(&editor->TOOLBAR(16), 0);
    SetMotionReverse(&editor->TOOLBAR(17), 0);
    SetMotionReverse(&editor->TOOLBAR(18), 0);
    JumpObjectMotionToEnd(&editor->TOOLBAR(15));
    switch (editor->state.current) {
    case EDITOR_RULE_ITEM:
        DrawEditedRuleText(editor, 0, LIST_ROWS, 1);
        break;
    case EDITOR_WIN_CONDITION:
        DrawWinGroupText(editor, 0, LIST_ROWS, 1);
        break;
    }
    LoadEditorTimelineTilemapA_021f82e4(editor);
    editor->listScroll = editor->savedListScroll;
    editor->listScrollTarget = editor->savedListScroll;
    LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, (s32) editor->listScroll, LIST_ROWS);
    if (reverse != 0) {
        SetEditorInputMode1(editor);
        ShowSlidingEditorControl_022033b4(editor, &editor->ruleItemPanel, reverse, 1);
    } else {
        SetEditorInputMode2(editor);
        ShowSlidingEditorControl_022033b4(editor, &editor->ruleItemPanel, reverse, 0);
    }
    SlideEditorListPanels(editor, 0, 0);
    switch (editor->state.current) {
    case EDITOR_RULE_ITEM:
        RefreshEditorRecordButtons(editor);
        break;
    case EDITOR_WIN_CONDITION:
        RefreshEditorListEntryButtons(editor);
        break;
    }
    PlaceDisplayObjectAt(&editor->ITEM_CURSOR, &editor->ruleItemButtons[editor->item]);
    if (editor->state.current != EDITOR_RULE_ITEM) {
        return;
    }
    if (IsSaveFlag2ClearOrEditLocked() == 0) {
        return;
    }
    PlaySoundIfEnabled(editor->sound29E8, ITEM_LIST_SOUND);
}
