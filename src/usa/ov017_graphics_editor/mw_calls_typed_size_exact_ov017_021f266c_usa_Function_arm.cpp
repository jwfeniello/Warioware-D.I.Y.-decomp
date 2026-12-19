/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderTextStampGlyphs ov017_021f266c_usa_Function
#define SetControlVisibility target_0200ea20
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define GetMessageString target_0200c3cc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define SetCanvasPixel target_01ff89bc
#define QueueCanvasToVram target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define GetGlyphImage target_021f1290
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef int s32;
#include "wwdiy/graphics_editor.h"

typedef int (*DecodeFn)(u8 **p);

extern "C" {
u8 *GetMessageString(void *msg, int id);
void InitCanvasSurface(GraphicsSurface *surface, int widthTiles, int heightTiles);
void FillCanvas(GraphicsSurface *surface, int value);
void SetCanvasPixel(GraphicsSurface *surface, int x, int y, int value);
void QueueCanvasToVram(GraphicsSurface *surface, int vramTarget, int offset);
void SetControlVisibility(GraphicsButton *button, int visible);
int GetSpriteTileNumber(u8 *sprite);
int NNS_G2dFontFindGlyphIndex(u8 *font, int code);
s8 *NNS_G2dFontGetCharWidthsFromIndex(u8 *font, int glyph);
u8 *GetGlyphImage(u8 *font, int glyph);

extern u8 gMessageBank[];
}

#define GLYPHS_PER_PAGE 11
#define ICON_SIZE 16
#define GLYPH_STRINGS 0xE001D /* message of each text option: its characters, 11 a page */
/* VRAM target 0x38: main and sub engine sprite tiles. */
#define BOTH_SPRITE_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
#define NO_GLYPH 0xffff

/* The NNS font: +4 the character code decoder, and through its resource
 * the cell width [0] and height [1]. */
#define DECODE(pp) ((*(DecodeFn *)(font + 4))(pp))
#define CELL (*(u8 **)(*(u8 **)font + 8))
#define ICON (editor->pageItemIcons[k])

/* Draws the 11 characters of textPage, from the string of the chosen text
 * option (message 0xE001D + textOptionGroup.selected, 11 characters and a
 * separator a page), with fonts[1] on the page item buttons: each glyph's
 * 1 bpp bitmap goes into pageItemIcons[k] centred in 16x16, then to the
 * button's sprite tiles. Spaces (ASCII or U+3000) and characters without a
 * glyph hide their button. */
extern "C" void RenderTextStampGlyphs(GraphicsEditor *editor)
{
    u8 *font; u8 *p;
    int j, k, dx, dy;

    p = GetMessageString(gMessageBank, editor->textOptionGroup.selected + GLYPH_STRINGS);
    font = editor->fonts[1].bytes;
    for (j = 0; j < editor->textPage; j++) {
        for (k = 0; k < GLYPHS_PER_PAGE; k++)
            DECODE(&p);
        p++;
    }
    dx = (ICON_SIZE - CELL[0]) / 2;
    dy = ICON_SIZE - CELL[1];
    for (k = 0; k < GLYPHS_PER_PAGE; k++) {
        int x0;
        GraphicsButton *button;
        int g;
        u8 *bits;
        InitCanvasSurface(&editor->pageItemIcons[k], 2, 2);
        while (*p == '\n')
            p++;
        if ((p[0] == 0xe3 && p[1] == 0x80 && p[2] == 0x80) || p[0] == ' ') { /* U+3000 or a space */
            SetControlVisibility(&editor->pageItemButtons[k], 0);
            NNS_G2dFontFindGlyphIndex(font, DECODE(&p));
            continue;
        }
        button = &editor->pageItemButtons[k];
        SetControlVisibility(button, 1);
        g = NNS_G2dFontFindGlyphIndex(font, DECODE(&p));
        bits = GetGlyphImage(font, g);
        if (g == NO_GLYPH || bits == 0) {
            SetControlVisibility(button, 0);
            continue;
        }
        {
            /* Character widths: [0] left space, [2] advance. */
            int advance = NNS_G2dFontGetCharWidthsFromIndex(font, g)[2];
            int left = NNS_G2dFontGetCharWidthsFromIndex(font, g)[0] + (ICON_SIZE - advance) / 2;
            int y, bit;
            FillCanvas(&ICON, 0);
            x0 = left + dx;

            for (y = 0, bit = 0; y < CELL[1]; y++) {
                for (j = 0; j < CELL[0]; j++) {
                    if ((u8)(*bits << bit) & 0x80)
                        SetCanvasPixel(&ICON, j + x0, dy + y, 1);
                    if (bit == 7) {
                        bit = 0;
                        bits++;
                    } else {
                        bit++;
                    }
                }
            }
            QueueCanvasToVram(&editor->pageItemIcons[k], BOTH_SPRITE_VRAM,
                                 GetSpriteTileNumber(button->widget.image) << 7);
        }
    }
}
