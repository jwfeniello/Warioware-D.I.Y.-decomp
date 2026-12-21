typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasLayerBuffer();
void QueueTileLayerUpload();

/* Copies the current surface of each of the four frames into frameBackups
 * and refreshes the frame's tile layer. */
void SaveFrameBuffersToBackup(GraphicsEditor *editor) {
    s32 frame;

    frame = 0;
    do {
        CopyCanvasLayerBuffer(&editor->frameBackups[frame], &editor->canvas[frame][editor->canvasBuffer]);
        QueueTileLayerUpload(&editor->subLayers[frame]);
        frame += 1;
    } while (frame < GRAPHICS_CANVAS_FRAMES);
}

/* Copies frameBackups back into the current surface of each frame. */
void RestoreFrameBuffersFromBackup(GraphicsEditor *editor) {
    s32 frame;

    frame = 0;
    do {
        CopyCanvasLayerBuffer(&editor->canvas[frame][editor->canvasBuffer], &editor->frameBackups[frame]);
        QueueTileLayerUpload(&editor->subLayers[frame]);
        frame += 1;
    } while (frame < GRAPHICS_CANVAS_FRAMES);
}
