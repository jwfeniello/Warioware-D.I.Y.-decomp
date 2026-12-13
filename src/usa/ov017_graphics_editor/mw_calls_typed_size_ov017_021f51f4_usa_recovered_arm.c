/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCanvasToEditTarget ov017_021f51f4_usa_recovered
#define gGraphicsEditFrame target_021a2c88
#define ReadPackedTileRegion target_01ff8ab0
#define gGraphicsEditTarget target_021a2c94
#define gGraphicsPartY target_021a2b8c
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartX target_021a2bc4
#define gGraphicsPartWidth target_021a2c84
#define GetGraphicsEditTargetData target_021f5ec8
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define CopySurfacePixelRegion target_01ff84c8
#define WritePackedTileRegion target_01ff8bc4
#define ExtractSurfacePixelMask target_01ff8d74
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

extern s32 gGraphicsPartY; /* part y, in tiles */
extern s32 gGraphicsPartHeight; /* part height */
extern s32 gGraphicsPartX; /* part x */
extern s32 gGraphicsPartWidth; /* part width */
extern s32 gGraphicsEditFrame; /* frame being edited (record slot for targets 2 and 5) */
extern u32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
s32 GetGraphicsEditTargetData(GraphicsEditor *, u32, s32);
void * DestructImageBuffer(GraphicsSurface *);
void ConstructImageBuffer(GraphicsSurface *);
void InitCanvasSurface(GraphicsSurface *, s32, u32);
void CopySurfacePixelRegion(GraphicsSurface *, s32, s32, u32, u32, GraphicsCanvas *, s32, s32);
void ReadPackedTileRegion(void *, u8 *);
void WritePackedTileRegion(GraphicsSurface *, u8 *);
void ExtractSurfacePixelMask(GraphicsCanvas *, s8 *, s32);

#define CURRENT_CANVAS (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])
#define TARGET_DATA(frame) ((u8 *) GetGraphicsEditTargetData(editor, gGraphicsEditTarget, (frame)))

/* Writes the canvas back into the data being edited: a background as
 * packed tiles, every frame of an object, a record slot through
 * ExtractSurfacePixelMask. A background or object part is copied into its
 * region (part x/y/width/height, in tiles) of the whole picture, which is
 * unpacked, changed and packed again. Nothing for target 5. */
void WriteCanvasToEditTarget(GraphicsEditor *editor) {
    GraphicsSurface background;
    GraphicsSurface frameImage;
    s32 sizeTiles;
    s32 frame;

    switch (gGraphicsEditTarget) {
    case GRAPHICS_EDIT_BACKGROUND:
        ReadPackedTileRegion(CURRENT_CANVAS, TARGET_DATA(gGraphicsEditFrame));
        return;
    case GRAPHICS_EDIT_OBJECT:
        frame = 0;
        do {
            ReadPackedTileRegion(&editor->canvas[frame][editor->canvasBuffer], TARGET_DATA(frame));
            frame += 1;
        } while (frame < GRAPHICS_CANVAS_FRAMES);
        return;
    case GRAPHICS_EDIT_COMIC_PANEL:
        ExtractSurfacePixelMask(CURRENT_CANVAS, (s8 *) GetGraphicsEditTargetData(editor, gGraphicsEditTarget, gGraphicsEditFrame), 1);
        return;
    case GRAPHICS_EDIT_BACKGROUND_PART:
        ConstructImageBuffer(&background);
        InitCanvasSurface(&background, 0x18, 0x10U);
        WritePackedTileRegion(&background, TARGET_DATA(gGraphicsEditFrame));
        CopySurfacePixelRegion(&background, gGraphicsPartX * 8, gGraphicsPartY * 8, gGraphicsPartWidth * 8, gGraphicsPartHeight * 8, CURRENT_CANVAS, 0, 0);
        ReadPackedTileRegion(&background, TARGET_DATA(gGraphicsEditFrame));
        DestructImageBuffer(&background);
        return;
    case GRAPHICS_EDIT_OBJECT_PART:
        ConstructImageBuffer(&frameImage);
        sizeTiles = (editor->objectSize + 1) * 2;
        InitCanvasSurface(&frameImage, sizeTiles, (u32) sizeTiles);
        WritePackedTileRegion(&frameImage, TARGET_DATA(gGraphicsEditFrame));
        CopySurfacePixelRegion(&frameImage, gGraphicsPartX * 8, gGraphicsPartY * 8, gGraphicsPartWidth * 8, gGraphicsPartHeight * 8, CURRENT_CANVAS, 0, 0);
        ReadPackedTileRegion(&frameImage, TARGET_DATA(gGraphicsEditFrame));
        DestructImageBuffer(&frameImage);

        return;
    case GRAPHICS_EDIT_COMIC_PANEL_PART:
        break;
    }
}
