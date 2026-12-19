/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildTextGlyphs main_020123a0_usa_BuildTextGlyphs
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetDisplayChild target_0201168c
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define GetUtf8SequenceLength target_020011ec
#define strncpy target_020ab4f0
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define OperatorNew target_02002840
#define ConstructSpriteB target_02011758
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define MemClear target_020b68d0
#define AddDisplayChild target_02010eb0
#define GetSpriteTileNumber target_0200aa84
#define CpuCopyCanvasToVram target_01ff8938
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

/* NitroSystem font data (NNSG2dFont: a pointer to its NNSG2dFontInformation). */
typedef u8 *Font;
#define FONT_INFO(font) ((font)[0])
#define FONT_ALTERNATE_CHAR(font) (*(u16 *)(FONT_INFO(font) + 2))  /* alterCharIndex */
#define FONT_GLYPH(font) (*(u8 **)(FONT_INFO(font) + 8))        /* pGlyph */
#define FONT_CELL_HEIGHT(font) (FONT_GLYPH(font)[1])            /* pGlyph->cellHeight */
#define FONT_FLAGS(font) (FONT_GLYPH(font)[7])                  /* pGlyph->flags: rotation */
#define CHAR_WIDTH(widths) (((s8 *)(widths))[2])                /* NNSG2dCharWidths.charWidth */
#define NO_GLYPH 0xffff
/* NNSi_G2dTextCanvasDrawText flags: the text centred on the point,
 * probably (NNS origin flags). */
#define GLYPH_TEXT_FLAGS 0x12

/* The direction the font draws in, passed by value. */
struct TextDirection { s8 x, y; };

extern "C" void ConstructImageBuffer(CanvasSurface *);
extern "C" void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
extern "C" int GetUtf8SequenceLength(const char *);
extern "C" void strncpy(char *, const char *, int);
extern "C" u32 NNS_G2dFontFindGlyphIndex(Font *font, int c);
extern "C" u8 *NNS_G2dFontGetCharWidthsFromIndex(Font *font, u32 c);
extern "C" u8 *OperatorNew(u32 size); /* callee ignores r1; the comparator sees its conditional mov as a read */
extern "C" u8 *ConstructSpriteB(u8 *);
extern "C" void NNS_G2dCharCanvasInitForOBJ1D(SceneCharCanvas *, u8 *characters, int widthTiles, int heightTiles, int colorMode);
extern "C" void *MemClear(void *, u32);
extern "C" void NNSi_G2dTextCanvasDrawText(SceneTextCanvas *, int x, int y, int color, int flags, char *text, TextDirection);
extern "C" void AddDisplayChild(u8 *message, u8 *child);
extern "C" int GetSpriteTileNumber(u8 *image);
extern "C" void CpuCopyCanvasToVram(CanvasSurface *, int target, int offset);
extern "C" int NNSi_G2dFontGetTextWidth(Font *font, u32 hSpace, char *s);
extern "C" u8 *GetDisplayChild(u8 *message, u32 i);
extern "C" void DestructImageBuffer(CanvasSurface *);

/* The stack frame of the retail code, in its order. */
struct TextFrame { TextDirection direction; u8 pad46[2]; SceneTextCanvas text; SceneCharCanvas canvas; };
struct GlyphFrame { char character[0x10]; CanvasSurface image; };

/* The fields of a character sprite (DisplaySpriteControl) the code writes, with
 * the OAM attribute 2 as bit fields: written through masks they compile
 * differently. */
struct GlyphSprite {
    u8 pad00[0x14];
    s16 x;                     /* 0x14 */
    s16 y;                     /* 0x16 */
    u8 pad18[0xc8 - 0x18];
    s16 objIndex;              /* 0xC8 DisplaySpriteControl.objIndex */
    u8 padca[0xe0 - 0xca];
    u32 cells;                 /* 0xE0 DisplaySpriteControl.cells */
    u8 pade4[0x164 - 0xe4];
    u16 charName : 10;         /* 0x164 DisplaySpriteControl.attributes */
    u16 priority : 2;
    u16 palette : 4;
    u8 pad166[0x16c - 0x166];
    s16 target;                /* 0x16C */
};

/* CActiveMessage: replaces the message's characters with `text`, one
 * sprite per UTF-8 character. Each character is drawn with `font` and
 * `color` into a `width` x `height`-pixel canvas, copied to OBJ VRAM at the
 * sprite's tiles (`target`, OBJ added) and shown by a new sprite with the
 * given cell bank, OAM character number, palette and priority, numbered
 * from `objIndex`. Characters are placed left to right, `spacing` pixels
 * apart (a space only advances). `valign` 0 centres the cell height in the
 * sprite, 1 moves it up by as much, 2 leaves it; `halign` 1 and 2 then
 * shift every character left by the full or half text width (right or
 * centre alignment). */
extern "C" void BuildTextGlyphs(u8 *message, u32 cells, u16 charName, s16 objIndex, u16 palette,
                                u16 priority, int target, int width, int height, const char *text,
                                int spacing, Font *font, int color, int halign, int valign) {
    GlyphFrame glyph;
    TextFrame f;
    DISPLAY_VIRTUAL(message)->RemoveAll();
    if (cells == 0 || text == 0)
        return;
    s16 x;
    int count;
    s16 yOffset;
    count = 0;
    x = 0;
    yOffset = 0;

    switch (valign) {
    case 0:
        yOffset = (s16)((height - (int)FONT_CELL_HEIGHT(font)) / 2);
        break;
    case 1:
        yOffset = (s16)(-(height - (int)FONT_CELL_HEIGHT(font)) / 2);
        break;
    case 2:
        break;
    }
    ConstructImageBuffer(&glyph.image);
    InitCanvasSurface(&glyph.image, width / 8, height / 8);
    while (*text != 0) {
        int n = GetUtf8SequenceLength(text);
        if (n == 0)
            break;
        strncpy(glyph.character, text, n);
        glyph.character[n] = 0;
        text += n;
        if (glyph.character[0] == ' ') {
            u32 c = NNS_G2dFontFindGlyphIndex(font, ' ');
            if (c == NO_GLYPH)
                c = FONT_ALTERNATE_CHAR(font);
            u8 *widths = NNS_G2dFontGetCharWidthsFromIndex(font, c);
            x = (s16)(x + (spacing + (CHAR_WIDTH(widths) - 2)));
            continue;
        }
        GlyphSprite *sprite = (GlyphSprite *)OperatorNew(sizeof(DisplaySpriteControl));
        if (sprite != 0)
            sprite = (GlyphSprite *)ConstructSpriteB((u8 *)sprite);
        sprite->cells = cells;
        sprite->charName = charName;
        sprite->objIndex = objIndex++;
        sprite->palette = palette;
        sprite->priority = priority;
        sprite->target = (s16)target | GRAPHICS_OBJ;
        sprite->y = yOffset;
        NNS_G2dCharCanvasInitForOBJ1D(&f.canvas, glyph.image.pixels, width / 8, height / 8,
                                      MENU_CHAR_COLORMODE_16);
        ((const MenuCharCanvasMethods *)f.canvas.methods)->clear(&f.canvas, 0);
        f.text.canvas = &f.canvas;
        f.text.font = font;
        f.text.horizontalSpacing = 0;
        f.text.verticalSpacing = 0;
        MemClear(&f.direction, 2);
        switch (FONT_FLAGS(font)) {
        case 0:
        case 7:
            f.direction.x = 1;
            break;
        case 1:
        case 2:
            f.direction.y = 1;
            break;
        case 3:
        case 4:
            f.direction.x = -1;
            break;
        case 5:
        case 6:
            f.direction.y = -1;
            break;
        }
        NNSi_G2dTextCanvasDrawText(&f.text, width / 2, height / 2, color, GLYPH_TEXT_FLAGS,
                                   glyph.character, f.direction);
        AddDisplayChild(message, (u8 *)sprite);
        int tile = GetSpriteTileNumber((u8 *)&sprite->objIndex);
        CpuCopyCanvasToVram(&glyph.image, target | GRAPHICS_OBJ, tile << 7);
        int advance = NNSi_G2dFontGetTextWidth((Font *)f.text.font, f.text.horizontalSpacing,
                                               glyph.character) + spacing;
        s16 center = (s16)(x + advance / 2);
        sprite->x = center;
        x = (s16)(center + advance / 2);
        count++;
    }
    switch (halign) {
    case 0:
        break;
    case 2: {
        for (u32 i = 0; i < count; i++) {
            u8 *child = GetDisplayChild(message, i);
            ((DisplayObject *)child)->x += (s16)(-x / 2);
        }
        break;
    }
    case 1: {
        for (u32 i = 0; i < count; i++) {
            u8 *child = GetDisplayChild(message, i);
            ((DisplayObject *)child)->x += (s16)(-x);
        }
        break;
    }
    }
    DestructImageBuffer(&glyph.image);
}
