/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWinConditionGroupList ov019_02202c3c_usa_object_argument
#define SetAnimationActive target_0200ee2c
#define gPalettes target_021a0a6c
#define IsEditorRuleSet target_02030ad8
#define LoadBackgroundDefault target_02007f08
#define RefreshWinGroupToolbar target_021fccf0
#define gSaveManagerHigh target_021cad24
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define DrawWinConditionGroupList target_021f7188
#define LoadEditorToolbarTilesBottom target_021f7734
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorMenuRowsTilemap target_021f84ec
#define ShowSlidingEditorControl_02203498 target_02203498
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[];
extern u8 gPalettes[];  /* a tile layer, probably main screen */
/* Menu/GTC background files (see LoadEditorTabBackground). */
extern s32 target_0220f170;
extern s32 target_0220f31c;
extern s32 target_0220f328;
/* IsEditorRuleSet(game, group): the win-condition group is used. */
s32 IsEditorRuleSet(s32 game, s32 group);
u32 SeekControlAnimationToEnd(EditorControl *);
void LoadTwoResources(s32 *);
void LoadBackgroundDefault(u8 *layer, s32, s32 *file, s32);
void SetControlVisibility(EditorControl *, s32);
void SetAnimationActive(EditorControl *, s32);
void SetControlPositionAndRefresh(EditorControl *, s16 x, s16 y);
void DrawWinConditionGroupList(MicrogameEditor *);
void LoadEditorToolbarTilesBottom(MicrogameEditor *);
void LoadEditorRowTilesOffset30(MicrogameEditor *);
void LoadEditorMenuRowsTilemap(MicrogameEditor *);
void RefreshWinGroupToolbar(MicrogameEditor *);
void ShowSlidingEditorControl_02203498(MicrogameEditor *, EditorPanel *, s32 reverse, s32 horizontal);
void SetEditorInputMode1(MicrogameEditor *);

#define EDITED_GAME (*(s32 *)(gSaveManagerHigh + 0xb2c))
#define TOOLBAR(i) controls2AC8[i]
#define GROUP_CURSOR ruleButtons[6]

/* Opens the list of win-condition groups on rulePanel. Clears item and
 * savedListScroll, sets the scene control's CONTROL_BUSY and input mode
 * 1, shows the cursor on the selected group's button and slides the panel
 * in (`reverse` as the direction). Toolbar: [2] active, [3] when the
 * group is used; [4], [9], [11], [15]-[18], [23]-[25], [28] and [29]
 * inactive. Loads the panel backgrounds, draws the group rows and tiles
 * and refreshes the toolbar for the group (RefreshWinGroupToolbar). */
void OpenWinConditionGroupList(MicrogameEditor *editor, s32 reverse) {
    EditorControl *button;

    editor->item = 0;
    editor->savedListScroll = 0;
    editor->control.flags = (u8) (editor->control.flags | CONTROL_BUSY);
    SetEditorInputMode1(editor);
    SetControlVisibility(&editor->GROUP_CURSOR, 1);
    button = &editor->ruleButtons[editor->rule];
    SetControlPositionAndRefresh(&editor->GROUP_CURSOR, button->x, button->y);
    ShowSlidingEditorControl_02203498(editor, &editor->rulePanel, reverse, 1);
    SetAnimationActive(&editor->TOOLBAR(2), 1);
    SetAnimationActive(&editor->TOOLBAR(3), IsEditorRuleSet(EDITED_GAME, editor->rule));
    SetAnimationActive(&editor->TOOLBAR(4), 0);
    SetAnimationActive(&editor->TOOLBAR(9), 0);
    SetAnimationActive(&editor->TOOLBAR(11), 0);
    SetAnimationActive(&editor->TOOLBAR(15), 0);
    SetAnimationActive(&editor->TOOLBAR(16), 0);
    SetAnimationActive(&editor->TOOLBAR(17), 0);
    SetAnimationActive(&editor->TOOLBAR(18), 0);
    SetAnimationActive(&editor->TOOLBAR(28), 0);
    SetAnimationActive(&editor->TOOLBAR(29), 0);
    SeekControlAnimationToEnd(&editor->TOOLBAR(15));
    SetAnimationActive(&editor->TOOLBAR(23), 0);
    SetAnimationActive(&editor->TOOLBAR(24), 0);
    SetAnimationActive(&editor->TOOLBAR(25), 0);
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(gPalettes, 0x34, &target_0220f31c, 0);
    LoadBackgroundDefault(gPalettes, 0x18, &target_0220f328, 0);
    DrawWinConditionGroupList(editor);
    LoadEditorToolbarTilesBottom(editor);
    LoadEditorRowTilesOffset30(editor);
    LoadEditorMenuRowsTilemap(editor);
    RefreshWinGroupToolbar(editor);
}
