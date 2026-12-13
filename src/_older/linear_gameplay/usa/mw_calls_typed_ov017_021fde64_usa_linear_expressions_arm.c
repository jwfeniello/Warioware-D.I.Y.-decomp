/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderResizedFramePreview ov017_021fde64_usa_linear_expressions
#define RenderResizedAnimationFrames target_021fdd2c
#define GetObjectSize target_02030fec
#define gGraphicsSelectorObject target_021a2ba4
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Returns the size index of an object. */
extern s32 GetObjectSize(u8 *, u32);
extern s32 gGraphicsSelectorObject; /* object copied from */
extern GraphicsAppState gSaveManagerHigh;
extern void RenderResizedAnimationFrames(GraphicsObjectMenu *, s32, s32, s32);

/* Offset that centres a picture of object size n in the 64 px square:
 * 32 - (n + 1) * 8, computed unsigned as in the retail code. */
#define CENTER_OFFSET(n) (0x20u - (((n) + 1) << 3))

/* Redraws the copy previews (RenderResizedAnimationFrames) at object size
 * `size` from frames of the source object's size: unchanged when the sizes
 * are equal; otherwise placed at the centring offset minus (to a smaller
 * size) or plus (to a larger one) the origin of the resize cursor. */
void RenderResizedFramePreview(GraphicsObjectMenu *menu, s32 size) {
    s32 sourceSize;
    sourceSize = GetObjectSize(gSaveManagerHigh.game, gGraphicsSelectorObject);
    if ((u32)size == (u32)sourceSize) {
        RenderResizedAnimationFrames(menu, size, 0, 0);
        return;
    }
    if (size < sourceSize) {
        RenderResizedAnimationFrames(menu, size,
                                     CENTER_OFFSET(sourceSize) - menu->resizeWidgets[RESIZE_CURSOR].originX,
                                     CENTER_OFFSET(sourceSize) - menu->resizeWidgets[RESIZE_CURSOR].originY);
        return;
    }
    RenderResizedAnimationFrames(menu, size,
                                 CENTER_OFFSET(sourceSize) + menu->resizeWidgets[RESIZE_CURSOR].originX,
                                 CENTER_OFFSET(sourceSize) + menu->resizeWidgets[RESIZE_CURSOR].originY);
}
