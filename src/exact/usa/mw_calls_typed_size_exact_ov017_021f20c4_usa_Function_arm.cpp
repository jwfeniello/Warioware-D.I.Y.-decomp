/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderColorButtonIcons ov017_021f20c4_usa_Function
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define gGraphicsEditTarget target_021a2c94
#define InitCanvasSurface target_01ff82f0
#define QueueCanvasToVram target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define GetTiledPixel4bpp target_0202ccb8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern "C" {
void InitCanvasSurface(GraphicsSurface *surface, int widthTiles, int heightTiles);
int GetCanvasPixel(GraphicsSurface *surface, int x, int y);
void SetCanvasPixel(GraphicsSurface *surface, int x, int y, int value);
void QueueCanvasToVram(GraphicsSurface *surface, int vramTarget, int offset);
int GetSpriteTileNumber(u8 *sprite);
int GetTiledPixel4bpp(u8 *pixels, int x, int y, int widthTiles);

extern int gGraphicsEditTarget; /* enum GraphicsEditTarget */
}

#define COLOR_COUNT 14
#define ICON_SIZE 16
#define PATTERN_BYTES 0x80 /* one own 16x16 pattern at 4 bpp */
#define FRAME_COLUMN 0xF0  /* x of the button frame in images2524[0] */
#define TRANSPARENT_PIXEL 0xE
/* VRAM target 0x38: main and sub engine sprite tiles. */
#define BOTH_SPRITE_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
/* The last pages are the own patterns: 1 for record slots, 2 otherwise. */
#define OWN_PATTERN_PAGES ((gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT || gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT_PART) ? 1 : 2)
/* colorButtons[i] from the byte address of the array: &editor->colorButtons[i]
 * folds the image offset into the base and compiles differently. */
#define COLOR_BUTTON(i) ((GraphicsButton *)((u8 *)editor + (unsigned long)&((GraphicsEditor *)0)->colorButtons) + (i))
#define PAGE (editor->optionPage)
#define ICON_ROWS (editor->images2524[0].heightTiles)

/* Draws the 14 icons of one page: each pixel is the button frame's pixel
 * (column FRAME_COLUMN of the colour sheet), or where the frame is
 * transparent the icon's pixel (transparent when 0). The retail code has
 * the loop twice, once per icon source. */
#define DRAW_ICONS(ICON_PIXEL)                                                \
    do {                                                                      \
        GraphicsSurface *icon = &editor->colorIcons[i];                       \
        int x, y;                                                             \
        InitCanvasSurface(icon, 2, 2);                                        \
        for (y = 0; y < ICON_SIZE; y++) {                                     \
            for (x = 0; x < ICON_SIZE; x++) {                                 \
                int a = ICON_PIXEL;                                           \
                int c = GetCanvasPixel(&editor->images2524[0], x + FRAME_COLUMN, \
                                       y + (int)(PAGE << 4));                 \
                if (c == TRANSPARENT_PIXEL) {                                 \
                    if (a == 0)                                               \
                        a = TRANSPARENT_PIXEL;                                \
                    SetCanvasPixel(icon, x, y, a);                            \
                } else {                                                      \
                    SetCanvasPixel(icon, x, y, c);                            \
                }                                                             \
            }                                                                 \
        }                                                                     \
        QueueCanvasToVram(icon, BOTH_SPRITE_VRAM,                          \
                             GetSpriteTileNumber(COLOR_BUTTON(i)->widget.image) << 7); \
    } while (++i < COLOR_COUNT);

/* Draws the icons of the colour buttons for the shown page (optionPage)
 * and sends them to the buttons' sprite tiles. Pages before the own
 * patterns take their icons from row optionPage of images2524[0]; the own
 * pattern pages take them from patternData. */
extern "C" void RenderColorButtonIcons(GraphicsEditor *editor)
{
    int i;
    int ownPages = OWN_PATTERN_PAGES;

    i = 0;
    if (PAGE < (ICON_ROWS >> 1) - ownPages) {
        DRAW_ICONS(GetCanvasPixel(&editor->images2524[0], x + (i << 4), y + (int)(PAGE << 4)));
    } else {
        DRAW_ICONS(GetTiledPixel4bpp((u8 *)editor->patternData +
                                         ((PAGE - ((ICON_ROWS >> 1) - OWN_PATTERN_PAGES)) * COLOR_COUNT + i) * PATTERN_BYTES + 4,
                                     x, y, 2));
    }
}
