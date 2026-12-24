typedef unsigned char u8;
typedef unsigned int u32;

#include "wwdiy/graphics_editor.h"
#include "wwdiy/scene.h"

extern "C" {
extern int gGraphicsEditTarget;
void CopyTilemap(BgLayer *, int x, int y, GraphicsImageC *);
void CopyWholeTilemap(BgLayer *, int, GraphicsImageC *);
void DrawTiledWindow(BgLayer *, u32 x, u32 y, u32 width, u32 height, GraphicsImageC *frame);
u32 GetTilemapCell(GraphicsImageC *, int x, int y);
void SetTilemapCell(BgLayer *, u32 x, u32 y, u32 cell);
}

/* GraphicsEditor.tilemaps used here. */
#define TILEMAP_SCREEN 0
#define TILEMAP_OBJECT_SCREEN 2
#define TILEMAP_VIEW_FRAME 4
#define TILEMAP_SCROLL_EDGES 7
/* The scroll arrows among GraphicsEditor.buttons. */
#define BUTTON_SCROLL_UP 28
#define BUTTON_SCROLL_DOWN 29
#define BUTTON_SCROLL_LEFT 30
#define BUTTON_SCROLL_RIGHT 31

#pragma always_inline on
/* Copies one cell of the scroll edge tilemap to the main BG0 layer. The
 * cast of the layer's address keeps it from being loaded once per loop. */
static inline void DrawEdge(GraphicsEditor *editor, int x, int y, int column, int row) {
    SetTilemapCell((BgLayer *)(u32)gBgLayers, x, y,
                   GetTilemapCell(&editor->tilemaps[TILEMAP_SCROLL_EDGES], column, row));
}

/* Draws the frame around the canvas view at its present size, with the
 * edges for the sides on which a scroll arrow is shown. */
extern "C" void DrawSelectionFrame(GraphicsEditor *editor) {
    CopyTilemap(gBgLayers, 0, 0, &editor->tilemaps[TILEMAP_SCREEN]);
    if (!editor->subEdit && gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT)
        CopyWholeTilemap(gBgLayers, 0, &editor->tilemaps[TILEMAP_OBJECT_SCREEN]);

    /* Pixels to tiles, made even, and no larger than the view. */
    int shown = editor->imageWidth * editor->zoomScale / 4096;
    u32 width = (shown / 8 + 2) & ~1u;
    shown = editor->imageHeight * editor->zoomScale / 4096;
    u32 height = (shown / 8 + 2) & ~1u;
    u32 limit = editor->viewMaxWidth / 8 + 2;
    if (width > limit)
        width = limit;
    limit = editor->viewMaxHeight / 8 + 2;
    if (height > limit)
        height = limit;

    const int x = editor->viewX / 8 + 16 - (width >> 1);
    const int y = editor->viewY / 8 + 12 - (height >> 1);
    DrawTiledWindow((BgLayer *)(u32)gBgLayers, x, y, width, height, &editor->tilemaps[TILEMAP_VIEW_FRAME]);
    if (editor->buttons[BUTTON_SCROLL_UP].visible) {
        DrawEdge(editor, x, y, 0, 0);
        DrawEdge(editor, x + width - 1, y, 2, 0);
        for (u32 i = 1; i < width - 1; i++)
            DrawEdge(editor, x + i, y, 1, 0);
    }
    if (editor->buttons[BUTTON_SCROLL_DOWN].visible) {
        DrawEdge(editor, x, y + height - 1, 0, 2);
        DrawEdge(editor, x + width - 1, y + height - 1, 2, 2);
        for (u32 i = 1; i < width - 1; i++)
            DrawEdge(editor, x + i, y + height - 1, 1, 2);
    }
    if (editor->buttons[BUTTON_SCROLL_LEFT].visible) {
        DrawEdge(editor, x, y, 0, 0);
        DrawEdge(editor, x, y + height - 1, 0, 2);
        for (u32 i = 1; i < height - 1; i++)
            DrawEdge(editor, x, y + i, 0, 1);
    }
    if (editor->buttons[BUTTON_SCROLL_RIGHT].visible) {
        DrawEdge(editor, x + width - 1, y, 2, 0);
        DrawEdge(editor, x + width - 1, y + height - 1, 2, 2);
        for (u32 i = 1; i < height - 1; i++)
            DrawEdge(editor, x + width - 1, y + i, 2, 1);
    }
}
