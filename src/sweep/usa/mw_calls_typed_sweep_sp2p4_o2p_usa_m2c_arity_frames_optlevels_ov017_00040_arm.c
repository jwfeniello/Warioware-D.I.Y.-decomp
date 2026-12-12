/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementCurrentEditorCounter ov017_021e93ec_usa_m2c_arity_frames_sweep_sp2p4_natural_o2p
#define IncrementCurrentEditorCounter ov017_021e944c_usa_m2c_arity_frames_sweep_sp2p4_natural_o2p
#define ApplyGraphicsListSelection target_021e94ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s32 ApplyGraphicsListSelection();

/* Page button: moves the option list of the current tool (stamp, text or
 * any other) one page back, then redraws it. */
void DecrementCurrentEditorCounter(GraphicsEditor *editor, s32 button) {
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        editor->stampPage--;
        break;
    case GRAPHICS_TOOL_TEXT:
        editor->textPage--;
        break;
    default:
        editor->optionPage--;
        break;
    }
    ApplyGraphicsListSelection(editor, (void *) button);
}

/* The same one page forward. */
void IncrementCurrentEditorCounter(GraphicsEditor *editor, s32 button) {
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        editor->stampPage++;
        break;
    case GRAPHICS_TOOL_TEXT:
        editor->textPage++;
        break;
    default:
        editor->optionPage++;
        break;
    }
    ApplyGraphicsListSelection(editor, (void *) button);
}
