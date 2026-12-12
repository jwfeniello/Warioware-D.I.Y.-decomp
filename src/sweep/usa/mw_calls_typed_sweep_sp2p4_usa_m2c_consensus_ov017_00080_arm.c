/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsEditorState ov017_021eca68_usa_m2c_consensus_sweep_sp2p4_byte
#define SetEntryAnimationIfChanged target_02011994
#define SetGraphicsEditorControlsFlag target_021ec958
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/graphics_editor.h"

extern M2C_UNK target_020c94f4; /* global whose word at 0x114 is cleared here; meaning unknown */
void SetEntryAnimationIfChanged(void *, s32, s32);
void SetGraphicsEditorControlsFlag(GraphicsEditor *, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *);

/* Clears the controls flag (SetGraphicsEditorControlsFlag), shows or hides
 * the brush panel as brushPanelSetting says, clears a word of the global
 * at 020c94f4, and when flag1CDCF is set gives main control 1 animation 1. */
void RefreshGraphicsEditorState(GraphicsEditor *editor) {
    SetGraphicsEditorControlsFlag(editor, 0);
    editor->brushPanelShown = editor->brushPanelSetting;
    DrawGraphicsEditorBrushPanel_021f33b0(editor);
    M2C_FIELD(&target_020c94f4, s32 *, 0x114) = 0;
    if (editor->flag1CDCF == 0) {
        return;
    }
    SetEntryAnimationIfChanged(&editor->buttons[1], 1, 0);
}
