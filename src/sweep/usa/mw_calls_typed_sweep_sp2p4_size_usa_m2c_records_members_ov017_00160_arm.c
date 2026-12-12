/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveCanvasUndoSnapshot ov017_021f1a80_usa_m2c_records_members_sweep_sp2p4_natural_s
#define CopyCanvasLayerBuffer target_02012c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

M2C_UNK *CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);

/* Keeps an undo state, once per action (undoSaved): for each frame the
 * current surface is copied over the other one, then the other one becomes
 * current, so the old current surface holds the state before the action. */
void SaveCanvasUndoSnapshot(GraphicsEditor *editor) {
    s32 other;
    s32 frame;
    u32 current;
    GraphicsCanvas *surfaces;

    if (editor->undoSaved != 0) {
        return;
    }
    editor->undoSaved = 1;
    frame = 0;
    do {
        current = editor->canvasBuffer;
        surfaces = editor->canvas[frame];
        other = current == 0;
        CopyCanvasLayerBuffer(&surfaces[other], &surfaces[current]);
        frame += 1;
    } while (frame < GRAPHICS_CANVAS_FRAMES);
    editor->canvasBuffer = editor->canvasBuffer == 0;
}
