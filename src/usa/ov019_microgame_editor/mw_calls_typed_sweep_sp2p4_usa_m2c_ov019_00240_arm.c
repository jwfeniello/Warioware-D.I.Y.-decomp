/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorStageControls ov019_022011e0_usa_m2c_sweep_sp2p4_byte
#define DrawEditorRegionPreviewBox ov019_022018bc_usa_m2c_sweep_sp2p4_natural
#define LoadEditorBufferedTilemap target_021f825c
#define SetMotionReverse target_0200ee2c
#define CopyCanvasLayerBuffer target_02012c1c
#define DrawDashedCanvasRectangle target_02013820
#define GetSpriteTileOffsetForEngine target_020168f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 SetMotionReverse();
 CopyCanvasLayerBuffer();
 DrawDashedCanvasRectangle();
 GetSpriteTileOffsetForEngine();
 LoadEditorBufferedTilemap();

#define DISABLE(control) ((control).inputFlags = (u8) ((control).inputFlags & ~CONTROL_ENABLED))

/* Deactivates sceneControlC84, clears CONTROL_ENABLED on toolbar controls
 * 3 and 9-14, sets halfWidth/halfHeight of areaControl to (128, 96), then
 * reloads the buffered tilemap (LoadEditorBufferedTilemap(editor,
 * drawGraphic): with tile graphic 0 when `drawGraphic` is set). */
/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov019_usa_180_1_arm.c. */
void ResetEditorStageControls(MicrogameEditor *editor, M2C_UNK drawGraphic) {
    SetMotionReverse(&editor->sceneControlC84, 0);
    DISABLE(editor->controls2AC8[3]);
    DISABLE(editor->controls2AC8[9]);
    DISABLE(editor->controls2AC8[11]);
    DISABLE(editor->controls2AC8[12]);
    DISABLE(editor->controls2AC8[13]);
    DISABLE(editor->controls2AC8[14]);
    DISABLE(editor->controls2AC8[10]);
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
    GetSpriteTileOffsetForEngine(editor->tileGraphics[2]);
}
