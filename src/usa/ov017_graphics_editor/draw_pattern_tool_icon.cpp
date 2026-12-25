typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
void FillCanvas(GraphicsSurface *surface, int value);
void FillCanvasRect(GraphicsSurface *surface, int x, int y, int width, int height, int value);
void SetCanvasPixel(GraphicsSurface *surface, int x, int y, int value);
int GetCanvasPixel(GraphicsSurface *surface, int x, int y);
u8 GetTiledPixel4bpp(const u8 *pixels, long x, long y, int widthTiles);

extern int gGraphicsEditTarget;
extern int gGraphicsColorPage;
extern short gGraphicsEditColor;
}

#define COLOR_COUNT 14
#define PATTERN_SIZE 16
#define PATTERN_BYTES 0x80             /* one own 16x16 pattern at 4 bpp */
#define FLIPPED (editor->optionToggle)

#pragma always_inline on
/* The last pages are the own patterns: 1 for record slots, 2 otherwise. */
static inline int OwnPatternPages() {
    return gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART ? 1 : 2;
}

/* One pixel of the brush; the icon shows it with a border of 8 pixels. */
static inline void SetBrushPixel(GraphicsEditor *editor, int x, int y, int pixel) {
    ((u8 *)editor->selectionPixels)[y * PATTERN_SIZE + x] = pixel;
    SetCanvasPixel(&editor->glyphSurface, x + 8, y + 8, pixel);
}

/* Copies the pattern to the brush; SOURCE_X and SOURCE_Y say which of its
 * pixels comes to (x, y). */
#define COPY_OWN_PATTERN(SOURCE_X, SOURCE_Y)                                                                   \
    for (int y = 0; y < PATTERN_SIZE; y++) {                                                                   \
        for (int x = 0; x < PATTERN_SIZE; x++)                                                                 \
            SetBrushPixel(editor, x, y, GetTiledPixel4bpp(pattern + 4, SOURCE_X, SOURCE_Y, 2));                \
    }
#define COPY_SHEET_PATTERN(SOURCE_X, SOURCE_Y)                                                                 \
    for (int y = 0; y < PATTERN_SIZE; y++) {                                                                   \
        for (int x = 0; x < PATTERN_SIZE; x++)                                                                 \
            SetBrushPixel(editor, x, y,                                                                        \
                          (u8)GetCanvasPixel(&editor->images2524[0], (SOURCE_X) + color * PATTERN_SIZE,        \
                                             (SOURCE_Y) + page * PATTERN_SIZE));                               \
    }

/* Makes the pattern of the chosen colour button the brush: copies its 16 x
 * 16 pixels, an own pattern on the last pages or one of the sheet, turned
 * (optionValue: quarter turns) and mirrored (optionToggle), and draws it as
 * the tool icon that is shown on the sprites of `vramTarget`. */
extern "C" void DrawPatternToolIcon(GraphicsEditor *editor, int vramTarget)
{
    editor->selectionWidth = PATTERN_SIZE;
    editor->selectionHeight = PATTERN_SIZE;
    editor->selectionData = editor->selectionPixels;
    FillCanvas(&editor->glyphSurface, 0);
    FillCanvasRect(&editor->glyphSurface, 6, 6, 20, 20, 1);

    int ownPages = OwnPatternPages();
    int page = gGraphicsColorPage;
    if (page >= editor->images2524[0].heightTiles / 2 - ownPages) {
        int firstOwnPage = (int)editor->images2524[0].heightTiles / 2 - OwnPatternPages();
        int item = gGraphicsEditColor + (page - firstOwnPage) * COLOR_COUNT;
        const u8 *pattern = (u8 *)editor->patternData + item * PATTERN_BYTES;
        switch (editor->optionValue) {
        case 0:
            COPY_OWN_PATTERN(FLIPPED ? 15 - x : x, y)
            break;
        case 1:
            COPY_OWN_PATTERN(FLIPPED ? 15 - y : y, 15 - x)
            break;
        case 2:
            COPY_OWN_PATTERN(FLIPPED ? x : 15 - x, 15 - y)
            break;
        case 3:
            COPY_OWN_PATTERN(FLIPPED ? y : 15 - y, x)
            break;
        }
    } else {
        int color = gGraphicsEditColor;
        switch (editor->optionValue) {
        case 0:
            COPY_SHEET_PATTERN(FLIPPED ? 15 - x : x, y)
            break;
        case 1:
            COPY_SHEET_PATTERN(FLIPPED ? 15 - y : y, 15 - x)
            break;
        case 2:
            COPY_SHEET_PATTERN(FLIPPED ? x : 15 - x, 15 - y)
            break;
        case 3:
            COPY_SHEET_PATTERN(FLIPPED ? y : 15 - y, x)
            break;
        }
    }
    editor->glyphReady = 1;
    editor->glyphVramTarget = vramTarget;
}
