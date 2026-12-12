/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectGridPanel_021ebf90 ov017_021ebf90_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gScreens target_020c94f4
#define SeekControlAnimationToEnd target_0200e360
#define ShowControlWithParams target_02012198
#define OpenEditorGridPanel target_021ebca4
#define DrawPickerAnimationName target_021ec440
#define WriteCanvasToEditTarget target_021f51f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
extern M2C_UNK gScreens;
/* The screen settings (ScreenSettings in wwdiy/microgame_play.h): [0] the
 * main and [1] the sub screen, 0x128 bytes each; +0x10 is a screen's
 * visible layers (DISPCNT bits 8-12). */
#define SCREEN_SETTINGS_WORD(offset) (*(s32 *)((u8 *)&gScreens + (offset)))
#define SCREEN_SETTINGS_SIZE 0x128
#define SCREEN_LAYERS 0x10
u32 SeekControlAnimationToEnd(void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void OpenEditorGridPanel(GraphicsEditor *);
void DrawPickerAnimationName(GraphicsEditor *);
void WriteCanvasToEditTarget(GraphicsEditor *);

/* Opens the frame picker grid: writes the canvas back to the edited data,
 * clears the picked animation, opens the grid panel, shows the animation
 * name, finishes the control at 0xC84, shows gridControl and clears its
 * callback, then shows layers 0x16 (BG1, BG2, OBJ) on the main screen and
 * 0x10 (OBJ) on the sub screen. */
void OpenEditorObjectGridPanel_021ebf90(GraphicsEditor *editor) {
    WriteCanvasToEditTarget(editor);
    editor->pickerAnimation = -1;
    OpenEditorGridPanel(editor);
    DrawPickerAnimationName(editor);
    SeekControlAnimationToEnd(editor->controlC84);
    ShowControlWithParams(editor->gridControl, 1, 0x10, 1, 1U);
    editor->gridControlCallback = gNoCallback;
    SCREEN_SETTINGS_WORD(SCREEN_LAYERS) = 0x16;
    SCREEN_SETTINGS_WORD(SCREEN_SETTINGS_SIZE + SCREEN_LAYERS) = 0x10;
}
