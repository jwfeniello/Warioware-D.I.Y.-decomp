/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_021f17f0 ov017_021f17f0_usa_m2c
#define SaveSelectionAndExitScene ov017_021ef00c_usa_m2c
#define HideGraphicsEditorPanels ov017_021efaf0_usa_m2c
#define DrawEditedAnimationName ov017_021f29d0_usa_m2c
#define ShowGraphicsModeControls_NoCursor ov017_021efb6c_usa_m2c
#define RefreshGraphicsSelectionView target_021ef75c
#define ReturnToPreviousScene target_020022b0
#define DrawSpriteText_020376c4 target_020376c4
#define gSaveManagerHigh target_021cad24
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtName target_02031018
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void ReturnToPreviousScene();
void DrawSpriteText_020376c4();
void RefreshGraphicsSelectionView();
extern GraphicsAppState gSaveManagerHigh;
extern s16 gGraphicsLastTool; /* tool to start with next time */
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditAnimation; /* its animation */
s32 GetObjectArtName();

/* Clamps *value to [low, high]. */
void ClampInt_021f17f0(s32 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

/* Remembers the current tool and marks the scene dirty. */
void SaveSelectionAndExitScene(GraphicsEditor *editor) {
    gGraphicsLastTool = editor->toolGroup.selected;
    ReturnToPreviousScene(editor->sceneManager);
}

/* Refreshes the selection view, then sets the active bit of button group
 * 0x5950 and clears it on the colour group and six other controls. */
void HideGraphicsEditorPanels(GraphicsEditor *editor) {
    RefreshGraphicsSelectionView();
    editor->selectionOptionGroup.active = 1;
    editor->colorGroup.active = 0;
    editor->colorMark.active = 0;
    editor->buttons[21].active = 0;
    editor->buttons[5].active = 0;
    editor->buttons[19].active = 0;
    editor->buttons[20].active = 0;
}

/* Draws the name of the animation being edited into frame widget 1. */
void DrawEditedAnimationName(GraphicsEditor *editor) {
    DrawSpriteText_020376c4(&editor->frameWidgets[FRAME_NAME_LABEL], GetObjectArtName(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation), 0xE);
}

/* Like HideGraphicsEditorPanels with group 0x5D20 in place of 0x5950, and
 * also sets the active bit of main controls 11-15. */
void ShowGraphicsModeControls_NoCursor(GraphicsEditor *editor) {
    RefreshGraphicsSelectionView();
    editor->tool9OptionGroup.active = 1;
    editor->colorGroup.active = 0;
    editor->colorMark.active = 0;
    editor->buttons[21].active = 0;
    editor->buttons[5].active = 0;
    editor->buttons[19].active = 0;
    editor->buttons[20].active = 0;
    editor->buttons[11].active = 1;
    editor->buttons[12].active = 1;
    editor->buttons[13].active = 1;
    editor->buttons[14].active = 1;
    editor->buttons[15].active = 1;
}
