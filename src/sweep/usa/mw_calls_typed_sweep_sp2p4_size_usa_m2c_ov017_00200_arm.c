/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveFrameBuffersToBackup ov017_021f57ac_usa_m2c_sweep_sp2p4_byte_s
#define RestoreFrameBuffersFromBackup ov017_021f5800_usa_m2c_sweep_sp2p4_byte_s
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasLayerBuffer();
void GetSpriteTileOffsetForEngine();

/* Copies the current surface of each of the four frames into frameBackups
 * and refreshes the frame's tile layer. */
void SaveFrameBuffersToBackup(GraphicsEditor *editor) {
    s32 frame;

    frame = 0;
    do {
        CopyCanvasLayerBuffer(&editor->frameBackups[frame], &editor->canvas[frame][editor->canvasBuffer]);
        GetSpriteTileOffsetForEngine(&editor->layers1CE04[frame]);
        frame += 1;
    } while (frame < GRAPHICS_CANVAS_FRAMES);
}

/* Copies frameBackups back into the current surface of each frame. */
void RestoreFrameBuffersFromBackup(GraphicsEditor *editor) {
    s32 frame;

    frame = 0;
    do {
        CopyCanvasLayerBuffer(&editor->canvas[frame][editor->canvasBuffer], &editor->frameBackups[frame]);
        GetSpriteTileOffsetForEngine(&editor->layers1CE04[frame]);
        frame += 1;
    } while (frame < GRAPHICS_CANVAS_FRAMES);
}
