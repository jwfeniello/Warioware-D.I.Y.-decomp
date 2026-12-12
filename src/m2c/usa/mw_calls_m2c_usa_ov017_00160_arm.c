/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_021f17f0 ov017_021f17f0_usa_m2c
#define SaveSelectionAndExitScene ov017_021ef00c_usa_m2c
#define HideGraphicsEditorPanels ov017_021efaf0_usa_m2c
#define DrawSelectedObjectName_021f29d0 ov017_021f29d0_usa_m2c
#define ShowGraphicsModeControls_NoCursor ov017_021efb6c_usa_m2c
#define RefreshGraphicsSelectionView target_021ef75c
#define SetSceneDirtyFlag target_020022b0
#define DrawSpriteText_020376c4 target_020376c4
#define GetObjectNameString target_02031018
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void SetSceneDirtyFlag();
void DrawSpriteText_020376c4();
void RefreshGraphicsSelectionView();
extern GraphicsAppState target_021cad24;
extern s16 target_020c0b5c; /* tool to start with next time */
extern s32 target_021a2bcc; /* object being edited */
extern s32 target_021a2c8c; /* its animation */
s32 GetObjectNameString();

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
    target_020c0b5c = editor->toolGroup.selected;
    SetSceneDirtyFlag(editor->sceneManager);
}

/* Refreshes the selection view, then sets the active bit of button group
 * 0x5950 and clears it on the colour group and six other controls. */
void HideGraphicsEditorPanels(GraphicsEditor *editor) {
    RefreshGraphicsSelectionView();
    editor->group5950.active = 1;
    editor->colorGroup.active = 0;
    editor->widget7A8C.active = 0;
    editor->buttons[21].active = 0;
    editor->buttons[5].active = 0;
    editor->buttons[19].active = 0;
    editor->buttons[20].active = 0;
}

/* Draws the name of the animation being edited into frame widget 1. */
void DrawSelectedObjectName_021f29d0(GraphicsEditor *editor) {
    DrawSpriteText_020376c4(&editor->frameWidgets[FRAME_NAME_LABEL], GetObjectNameString(target_021cad24.game, target_021a2bcc, target_021a2c8c), 0xE);
}

/* Like HideGraphicsEditorPanels with group 0x5D20 in place of 0x5950, and
 * also sets the active bit of main controls 11-15. */
void ShowGraphicsModeControls_NoCursor(GraphicsEditor *editor) {
    RefreshGraphicsSelectionView();
    editor->group5D20.active = 1;
    editor->colorGroup.active = 0;
    editor->widget7A8C.active = 0;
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
