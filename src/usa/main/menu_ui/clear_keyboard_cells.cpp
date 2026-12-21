#include "wwdiy/menu_ui.h"

extern "C" {
int GetSpriteTileNumber(void *);
void ConstructImageBuffer(CanvasSurface *);
void DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, int, int);
void FillCanvas(CanvasSurface *, int);
void CopyCanvasToVram(CanvasSurface *, int, int);
}

/* VRAM target: main engine OBJ (canvas.h). */
#define CELL_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)

/* The cells addressed from the keyboard's start: keyboard->cells[i].image
 * compiles to a different address computation. */
#define CELL_ARRAY(keyboard)     ((MenuSprite *)((char *)(keyboard) + (unsigned long)&((Keyboard *)0)->cells))

/* Clears the characters of the first `length` text cells (an empty
 * 16 x 16 image sent to each cell sprite's main OBJ characters). */
extern "C" void ClearKeyboardCells(Keyboard *keyboard) {
    CanvasSurface image;
    ConstructImageBuffer(&image);
    InitCanvasSurface(&image, 2, 2);
    FillCanvas(&image, 0);
    for (int i = 0; i < keyboard->length; i++)
        CopyCanvasToVram(&image, CELL_TARGET,
                         GetSpriteTileNumber(CELL_ARRAY(keyboard)[i].image) * SCENE_OBJ_TILE_BYTES);
    DestructImageBuffer(&image);
}
