/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsEditorState ov017_021eca68_usa_m2c_consensus_sweep_sp2p4_byte
#define SetGraphicsEditorControlsFlag target_021ec958
#define gScreens target_020c94f4
#define SetEntryAnimationIfChanged target_02011994
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern M2C_UNK gScreens;
/* The screen settings (ScreenSettings in wwdiy/microgame_play.h): [0] the
 * main and [1] the sub screen, 0x128 bytes each; +0x10 is a screen's
 * visible layers (DISPCNT bits 8-12). */
#define SCREEN_SETTINGS_WORD(offset) (*(s32 *)((u8 *)&gScreens + (offset)))
#define SCREEN_SETTINGS_SIZE 0x128
#define SCREEN_LAYERS 0x10
#define SCREEN_SETTINGS_114 0x114 /* a word of the main screen's settings; meaning unknown */
void SetEntryAnimationIfChanged(void *, s32, s32);
void SetGraphicsEditorControlsFlag(GraphicsEditor *, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *);

/* Clears the controls flag (SetGraphicsEditorControlsFlag), shows or hides
 * the brush panel as brushPanelSetting says, clears word 0x114 of the
 * main screen settings, and when flag1CDCF is set gives main control 1 animation 1. */
void RefreshGraphicsEditorState(GraphicsEditor *editor) {
    SetGraphicsEditorControlsFlag(editor, 0);
    editor->brushPanelShown = editor->brushPanelSetting;
    DrawGraphicsEditorBrushPanel_021f33b0(editor);
    SCREEN_SETTINGS_WORD(SCREEN_SETTINGS_114) = 0;
    if (editor->flag1CDCF == 0) {
        return;
    }
    SetEntryAnimationIfChanged(&editor->buttons[1], 1, 0);
}
