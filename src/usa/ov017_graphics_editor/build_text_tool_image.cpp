typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

/* NitroSystem's font (NNSG2dFont): its resource and the function that
 * reads one character code from a string and moves past it. */
struct Font {
    u8 *resource;
    int (*nextCharacter)(const u8 **);
};
/* The cell width [0] and height [1] of the resource's glyphs. */
#define CELL (*(u8 **)(font->resource + 8))

extern "C" {
void MIi_CpuClear32(u32 value, void *to, u32 size);
const u8 *GetMessageString(void *bank, int id);
int NNS_G2dFontFindGlyphIndex(Font *font, int code);
s8 *NNS_G2dFontGetCharWidthsFromIndex(Font *font, int glyph);
u8 *GetGlyphImage(Font *font, int glyph);
void FillCanvas(GraphicsSurface *surface, int value);
void FillCanvasRect(GraphicsSurface *surface, int x, int y, int width, int height, int value);
void SetCanvasPixel(GraphicsSurface *surface, int x, int y, int value);

extern u8 gMessageBank[];
extern int gGraphicsEditTarget;
extern const u16 gTextBrushSizes[3][3];      /* [fontSet][textCharSet] */
extern const u8 gTextIconBackgrounds[];      /* by textColor - 1: a colour the glyph shows on */
}

#define GLYPHS_PER_PAGE 11
#define GLYPH_STRINGS 0xE001D  /* message of each text option: its characters, 11 a page */
#define ICON_SIZE 32
#define NO_GLYPH 0xffff
#define BLACK 1
#define WHITE 14
#define PIXELS ((u8 *)editor->selectionPixels)
#define FLIPPED (editor->textToggle)

/* Makes the chosen character the brush of the text tool: draws its glyph
 * in the middle of the brush in the font style, size and colour, turned
 * (textValue: quarter turns) and mirrored (textToggle), and as the tool
 * icon that is shown on the sprites of `vramTarget`. In a comic panel the
 * brush gets an outline, black or around black letters white; the brush
 * keeps its size, so the outline ends at its edges. */
extern "C" void BuildTextToolImage(GraphicsEditor *editor, int vramTarget)
{
    u16 size = gTextBrushSizes[editor->fontSet][editor->textCharSet];
    Font *font = (Font *)&editor->fonts[editor->textCharSet];

    editor->selectionWidth = size;
    editor->selectionHeight = size;
    editor->selectionData = editor->selectionPixels;
    editor->brushMask = 0;
    MIi_CpuClear32(0, editor->selectionPixels, editor->selectionWidth * editor->selectionHeight);

    const u8 *text = GetMessageString(gMessageBank, editor->textOptionGroup.selected + GLYPH_STRINGS);
    for (int page = 0; page < editor->textItemPage; page++) {
        for (int i = 0; i < GLYPHS_PER_PAGE; i++)
            font->nextCharacter(&text);
        text++;                                       /* the line break after a page */
    }
    for (int i = 0; i < editor->textItem; i++)
        font->nextCharacter(&text);
    int glyph = NNS_G2dFontFindGlyphIndex(font, font->nextCharacter(&text));

    FillCanvas(&editor->glyphSurface, 0);
    FillCanvasRect(&editor->glyphSurface, 4, 4, 24, 24, gTextIconBackgrounds[editor->textColor - 1]);
    if (glyph != NO_GLYPH) {
        u8 *bits;
        int height;
        int left, iconLeft, top, iconTop;             /* of the turned glyph */
        int row, bit;
        int advance;
        int space;
        int x, y;

        /* Character widths: [0] left space, [2] advance. */
        bits = GetGlyphImage(font, glyph);
        advance = NNS_G2dFontGetCharWidthsFromIndex(font, glyph)[2];
        height = CELL[1];
        space = NNS_G2dFontGetCharWidthsFromIndex(font, glyph)[0];

        long uprightTop = (size - height) / 2;
        long uprightLeft = (size - advance) / 2;
        long uprightIconTop = (ICON_SIZE - height) / 2;
        long uprightIconLeft = (ICON_SIZE - advance) / 2;
        left = uprightLeft;
        top = uprightTop;
        iconLeft = uprightIconLeft;
        iconTop = uprightIconTop;
        if (editor->textValue == 1 || editor->textValue == 3) {
            left = uprightTop;
            top = uprightLeft;
            iconLeft = uprightIconTop;
            iconTop = uprightIconLeft;
        }

        for (row = 0, bit = 0; row < CELL[1]; row++) {
            for (int column = 0; column < CELL[0]; column++) {
                if ((u8)(*bits << bit) & 0x80) {
                    switch (editor->textValue) {
                    case 0:
                        y = row;
                        x = FLIPPED ? advance - 1 - (column + space) : column + space;
                        break;
                    case 1:
                        x = height - 1 - row;
                        y = FLIPPED ? advance - 1 - (column + space) : column + space;
                        break;
                    case 2:
                        y = height - 1 - row;
                        x = FLIPPED ? column + space : advance - 1 - (column + space);
                        break;
                    case 3:
                        x = row;
                        y = !FLIPPED ? advance - 1 - (column + space) : column + space;
                        break;
                    }
                    PIXELS[(top + y) * size + (left + x)] = editor->textColor;
                    SetCanvasPixel(&editor->glyphSurface, iconLeft + x, iconTop + y, editor->textColor);

                    if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL) {
                        int neighbours[4] = {-1, -1, -1, -1};
                        if (x >= 1)
                            neighbours[0] = left + x - 1 + (top + y) * size;
                        if (x <= size - 2)
                            neighbours[1] = left + x + 1 + (top + y) * size;
                        if (y >= 1)
                            neighbours[2] = left + x + (top + y - 1) * size;
                        if (y <= size - 2)
                            neighbours[3] = left + x + (top + y + 1) * size;
                        for (int i = 0; i < 4; i++) {
                            if (neighbours[i] >= 0 && PIXELS[neighbours[i]] == 0) {
                                if (editor->textColor == BLACK)
                                    PIXELS[neighbours[i]] = WHITE;
                                else
                                    PIXELS[neighbours[i]] = BLACK;
                            }
                        }
                    }
                }
                if (bit == 7) {
                    bit = 0;
                    bits++;
                } else {
                    bit++;
                }
            }
        }
    }
    editor->glyphReady = 1;
    editor->glyphVramTarget = vramTarget;
}
