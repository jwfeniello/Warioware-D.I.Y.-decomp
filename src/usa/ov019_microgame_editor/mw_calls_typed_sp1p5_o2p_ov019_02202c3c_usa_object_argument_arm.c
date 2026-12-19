/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWinConditionGroupList ov019_02202c3c_usa_object_argument
#define SetMotionReverse target_0200ee2c
#define gPalettes target_021a0a6c
#define IsWinConditionGroupUsed target_02030ad8
#define LoadPaletteFileForTarget target_02007f08
#define RefreshWinGroupToolbar target_021fccf0
#define gSaveManagerHigh target_021cad24
#define gMicrogameEditorFolder target_0220f170
#define str_GTCEB1_NCLR target_0220f31c
#define str_GTCEO1_NCLR target_0220f328
#define JumpObjectMotionToEnd target_0200e360
#define SetRomDirectory target_0200136c
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObject target_0200ef44
#define DrawWinConditionGroupList target_021f7188
#define LoadWinConditionsCornerIcon target_021f7734
#define LoadWinGroupCornerIcon target_021f77a8
#define LoadEditorMenuRowsTilemap target_021f84ec
#define ShowSlidingEditorControl_02203498 target_02203498
#define SetEditorBgMode1 target_022043bc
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
extern s32 gMicrogameEditorFolder;
extern s32 str_GTCEB1_NCLR;
extern s32 str_GTCEO1_NCLR;
/* IsWinConditionGroupUsed(game, group): the win-condition group is used. */
s32 IsWinConditionGroupUsed(s32 game, s32 group);
u32 JumpObjectMotionToEnd(EditorControl *);
void SetRomDirectory(s32 *);
void LoadPaletteFileForTarget(u8 *layer, s32, s32 *file, s32);
void SetControlVisibility(EditorControl *, s32);
void SetMotionReverse(EditorControl *, s32);
void PlaceDisplayObject(EditorControl *, s16 x, s16 y);
void DrawWinConditionGroupList(MicrogameEditor *);
void LoadWinConditionsCornerIcon(MicrogameEditor *);
void LoadWinGroupCornerIcon(MicrogameEditor *);
void LoadEditorMenuRowsTilemap(MicrogameEditor *);
void RefreshWinGroupToolbar(MicrogameEditor *);
void ShowSlidingEditorControl_02203498(MicrogameEditor *, EditorPanel *, s32 reverse, s32 horizontal);
void SetEditorBgMode1(MicrogameEditor *);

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
    SetEditorBgMode1(editor);
    SetControlVisibility(&editor->GROUP_CURSOR, 1);
    button = &editor->ruleButtons[editor->rule];
    PlaceDisplayObject(&editor->GROUP_CURSOR, button->x, button->y);
    ShowSlidingEditorControl_02203498(editor, &editor->rulePanel, reverse, 1);
    SetMotionReverse(&editor->TOOLBAR(2), 1);
    SetMotionReverse(&editor->TOOLBAR(3), IsWinConditionGroupUsed(EDITED_GAME, editor->rule));
    SetMotionReverse(&editor->TOOLBAR(4), 0);
    SetMotionReverse(&editor->TOOLBAR(9), 0);
    SetMotionReverse(&editor->TOOLBAR(11), 0);
    SetMotionReverse(&editor->TOOLBAR(15), 0);
    SetMotionReverse(&editor->TOOLBAR(16), 0);
    SetMotionReverse(&editor->TOOLBAR(17), 0);
    SetMotionReverse(&editor->TOOLBAR(18), 0);
    SetMotionReverse(&editor->TOOLBAR(28), 0);
    SetMotionReverse(&editor->TOOLBAR(29), 0);
    JumpObjectMotionToEnd(&editor->TOOLBAR(15));
    SetMotionReverse(&editor->TOOLBAR(23), 0);
    SetMotionReverse(&editor->TOOLBAR(24), 0);
    SetMotionReverse(&editor->TOOLBAR(25), 0);
    SetRomDirectory(&gMicrogameEditorFolder);
    LoadPaletteFileForTarget(gPalettes, 0x34, &str_GTCEB1_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x18, &str_GTCEO1_NCLR, 0);
    DrawWinConditionGroupList(editor);
    LoadWinConditionsCornerIcon(editor);
    LoadWinGroupCornerIcon(editor);
    LoadEditorMenuRowsTilemap(editor);
    RefreshWinGroupToolbar(editor);
}
