/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetGraphicsCanvasForAssetType ov017_021e4ff0_usa_event_modes
#define InitPreviewDescriptor target_02016854
#define SetupGraphicsCanvasView target_021e495c
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartWidth target_021a2c84
#define gGraphicsEditTarget target_021a2c94
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* VRAM targets of InitPreviewDescriptor (bits in wwdiy/canvas.h). */
#define MAIN_BG3 0x17                  /* GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3 */
#define SUB_BG3 0x27                   /* GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3 */
#define SUB_OBJ 0x28                   /* GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ */

extern s32 gGraphicsPartHeight; /* part edits: height in tiles */
extern s32 gGraphicsPartWidth; /* part edits: width in tiles */
extern u32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
s32 GetSpriteTileNumber(void *);
void InitPreviewDescriptor(GraphicsTileLayer *, GraphicsCanvas *, s32, u16);
void SetupGraphicsCanvasView(GraphicsEditor *, s32, u32, u32, s32, s32, s32, s32);

/* Sets up the canvas of `frame` for what is edited, then calls
 * SetupGraphicsCanvasView with the surface size, image size and fit zoom:
 * - a piece (subEdit): 16x16 at zoom 8, or 64x64 at zoom 2 (subEditLarge);
 * - a background or record slot: 192x128 at zoom 1;
 * - an object frame: a 64x64 surface holding a 16-64 px image by
 *   objectSize, shown through the sprite tiles of objectFrameSprites[frame];
 * - a part (targets 3-5): gGraphicsPartWidth x gGraphicsPartHeight tiles.
 * It also binds the frame's main and sub engine tile layers and sets the
 * view position and the largest view size. */
void ResetGraphicsCanvasForAssetType(GraphicsEditor *editor, s32 frame, s32 data) {
    u16 tileOffset;

    if (editor->subEdit != 0) {
        InitPreviewDescriptor(&editor->mainLayers[frame], &editor->mainCanvas[frame], MAIN_BG3, 2);
        InitPreviewDescriptor(&editor->subLayers[frame], &editor->subCanvas[frame], SUB_BG3, 2);
        if (editor->subEditLarge == 0) {
            editor->zoom = 8;
            editor->targetScrollX = 8;
            editor->targetScrollY = 8;
            editor->viewMaxWidth = 0x80;
            editor->viewMaxHeight = 0x80;
            SetupGraphicsCanvasView(editor, frame, 0x10U, 0x10U, 0x10, 0x10, 8, data);
            return;
        }
        editor->zoom = 2;
        editor->targetScrollX = 0x20;
        editor->targetScrollY = 0x20;
        editor->viewMaxWidth = 0x80;
        editor->viewMaxHeight = 0x80;
        SetupGraphicsCanvasView(editor, frame, 0x40U, 0x40U, 0x40, 0x40, 2, data);
        return;
    }
    switch (gGraphicsEditTarget) {
    case GRAPHICS_EDIT_BACKGROUND:
    case GRAPHICS_EDIT_COMIC_PANEL:
        InitPreviewDescriptor(&editor->mainLayers[frame], &editor->mainCanvas[frame], MAIN_BG3, 2);
        InitPreviewDescriptor(&editor->subLayers[frame], &editor->subCanvas[frame], SUB_BG3, 2);
        editor->viewX = 0;
        editor->viewY = 0;
        editor->viewMaxWidth = 0xC0;
        editor->viewMaxHeight = 0x80;
        SetupGraphicsCanvasView(editor, frame, 0xC0U, 0x80U, 0xC0, 0x80, 1, data);
        break;
    case GRAPHICS_EDIT_OBJECT:
        /* objectFrameSprites[frame].image, computed as integers: the member access
         * compiles differently. */
        tileOffset = (u16) GetSpriteTileNumber((void *) ((frame * (s32) sizeof(GraphicsWidget)) + (s32) editor->objectFrameSprites + 0xC8));
        InitPreviewDescriptor(&editor->mainLayers[frame], &editor->mainCanvas[frame], MAIN_BG3, 2);
        InitPreviewDescriptor(&editor->subLayers[frame], &editor->subCanvas[frame], SUB_OBJ, tileOffset);
        editor->viewX = -0x20;
        editor->viewY = 0;
        editor->viewMaxWidth = 0x80;
        editor->viewMaxHeight = 0x80;
        switch ((u32) editor->objectSize) {
        case 0:
            SetupGraphicsCanvasView(editor, frame, 0x40U, 0x40U, 0x10, 0x10, 8, data);
            return;
        case 1:
            SetupGraphicsCanvasView(editor, frame, 0x40U, 0x40U, 0x20, 0x20, 4, data);
            return;
        case 2:
            SetupGraphicsCanvasView(editor, frame, 0x40U, 0x40U, 0x30, 0x30, 2, data);
            return;
        case 3:
            SetupGraphicsCanvasView(editor, frame, 0x40U, 0x40U, 0x40, 0x40, 2, data);
            return;
        default: break;
        }
        break;
    case GRAPHICS_EDIT_BACKGROUND_PART:
    case GRAPHICS_EDIT_OBJECT_PART:
    case GRAPHICS_EDIT_COMIC_PANEL_PART:
        InitPreviewDescriptor(&editor->mainLayers[frame], &editor->mainCanvas[frame], MAIN_BG3, 2);
        InitPreviewDescriptor(&editor->subLayers[frame], &editor->subCanvas[frame], SUB_BG3, 2);
        editor->viewX = 0;
        editor->viewY = 0;
        editor->viewMaxWidth = 0xC0;
        editor->viewMaxHeight = 0x80;
        SetupGraphicsCanvasView(editor, frame, gGraphicsPartWidth * 8, gGraphicsPartHeight * 8, gGraphicsPartWidth * 8, gGraphicsPartHeight * 8, 1, data);
        break;
    default:
        break;

    }
    return;
}
