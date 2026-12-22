typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_graphics.h"

s32 CopyCanvasLayerBuffer();
s32 DrawDashedCanvasRectangle();
s32 QueueTileLayerUpload();
s32 LoadEditorBufferedTilemap();

#define DISABLE(control) ((control).inputFlags = (u8) ((control).inputFlags & ~CONTROL_ENABLED))

/* Deactivates sceneControlC84, clears CONTROL_ENABLED on toolbar controls
 * 3 and 9-14, sets halfWidth/halfHeight of areaControl to (128, 96), then
 * reloads the buffered tilemap (LoadEditorBufferedTilemap(editor,
 * drawGraphic): with tile graphic 0 when `drawGraphic` is set). */
/* Older version, not used by the build: the current source of this function is src/usa/ov019_microgame_editor/reset_editor_stage_controls.c. */
void ResetEditorStageControls(MicrogameEditor *editor, s32 drawGraphic) {
    SetMotionReverse(&editor->sceneControlC84, 0);
    DISABLE(editor->controls2AC8[TOOLBAR_VIEW_BACK]);
    DISABLE(editor->controls2AC8[TOOLBAR_NEXT]);
    DISABLE(editor->controls2AC8[TOOLBAR_BACK]);
    DISABLE(editor->controls2AC8[TOOLBAR_BACK_TOP]);
    DISABLE(editor->controls2AC8[TOOLBAR_CANCEL]);
    DISABLE(editor->controls2AC8[TOOLBAR_CANCEL_TOP]);
    DISABLE(editor->controls2AC8[TOOLBAR_NEXT_TOP]);
    editor->areaControl.halfWidth = 128;
    editor->areaControl.halfHeight = 96;
    LoadEditorBufferedTilemap(editor, drawGraphic);
}

/* Redraws the second canvas: copies the first canvas into it, sets its clip
 * rectangle to the whole surface and, when a motion preview is placed,
 * draws the preview area as a dashed rectangle (colour 5, 3; the dash phase
 * is the integer part of the scene control's time), offset by 32 pixels.
 * Then refreshes tile layer 2. */
void DrawEditorRegionPreviewBox(MicrogameEditor *editor) {
    s32 phase;

    CopyCanvasLayerBuffer(editor->canvas2B8F8, editor->canvas2B878);
    ((CanvasSurface *)editor->canvas2B8F8)->clipLeft = 0;
    ((CanvasSurface *)editor->canvas2B8F8)->clipTop = 0;
    ((CanvasSurface *)editor->canvas2B8F8)->clipRight = ((CanvasSurface *)editor->canvas2B8F8)->widthTiles * CANVAS_TILE;
    ((CanvasSurface *)editor->canvas2B8F8)->clipBottom = ((CanvasSurface *)editor->canvas2B8F8)->heightTiles * CANVAS_TILE;
    if (editor->motionPreview != 0) {
        phase = editor->control.time >> 12;
        DrawDashedCanvasRectangle(editor->canvas2B8F8, editor->areaLeft + 32, editor->areaTop + 32, editor->areaRight + 32, editor->areaBottom + 32, 5, 3, &phase);
    }
    QueueTileLayerUpload(editor->tileGraphics[2]);
}
