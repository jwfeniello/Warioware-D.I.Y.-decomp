/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGraphicsToolPaletteOffset ov017_021f5de8_usa_m2c_consensus_control_sweep_sp2p4_default_last_4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern u32 target_021a2c94; /* enum GraphicsEditTarget */

/* Colour the canvas is cleared with (FillBufferRange in
 * SetupGraphicsCanvasView): 0 for object frames and pieces edited on their
 * own, 14 for backgrounds and record slots. */
s32 GetGraphicsToolPaletteOffset(GraphicsEditor *editor) {
    if (editor->subEdit != 0) {
        return 0;
    }
    switch (target_021a2c94) {
    case GRAPHICS_EDIT_BACKGROUND:
        return 0xE;
    case GRAPHICS_EDIT_OBJECT:
        return 0;
    case GRAPHICS_EDIT_RECORD_SLOT:
        return 0xE;
    case GRAPHICS_EDIT_BACKGROUND_PART:
        return 0xE;
    case GRAPHICS_EDIT_OBJECT_PART:
        return 0;
    case GRAPHICS_EDIT_RECORD_SLOT_PART:
        return 0xE;
    default:
        return 0;
    }
}
