/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGlyph main_0203c3c8_usa_DrawGlyph
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define FillBufferRange target_01ff8398
#define CopyClampedBufferRange target_01ff8488
#define DrawGlyphWithDefault target_01ff8724
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define GetSpriteTileNumber target_0200aa84
#define SetCanvasPixel target_01ff89bc
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define FONT_INFO(dec) (*(u8 **)((dec)->table + 8))

struct Builder {
    u8 data[0x28];
};

struct Decoder {
    u8 *table;
    int (*next)(u8 **);
};

extern "C" {
int NNS_G2dFontFindGlyphIndex(Decoder *, int);
u8 *NNS_G2dFontGetCharWidthsFromIndex(Decoder *, int);
int GetSpriteTileNumber(void *);
void FillBufferRange(Builder *, int);
void CopyClampedBufferRange(Builder *, int, int, int, int);
void SetCanvasPixel(Builder *, int, int, int);
void DrawGlyphWithDefault(Builder *, int, int);
void CopyTilesWithDefault(Builder *, int, int);
}

extern "C" void DrawGlyph(u8 *obj, u8 *entry, int clear, int alt, Builder *b, Decoder *dec,
                                             u8 **text, u8 blend) {
    while (**text == '\r' || **text == '\n')
        (*text)++;
    int code = dec->next(text);
    int glyph = NNS_G2dFontFindGlyphIndex(dec, code);
    int base = GetSpriteTileNumber(entry + 0xc8);
    if (glyph == 0xffff) {
        FillBufferRange(b, 0);
        DrawGlyphWithDefault(b, 0x18, base << 7);
        return;
    }
    u8 *info = FONT_INFO(dec);
    u8 *bits = info + 8 + glyph * *(u16 *)(info + 2);
    if (glyph == 0xffff || bits == 0)
        return;
    NNS_G2dFontGetCharWidthsFromIndex(dec, glyph);
    unsigned h = FONT_INFO(dec)[1];
    u8 *cw = NNS_G2dFontGetCharWidthsFromIndex(dec, glyph);
    int left = 7 - ((unsigned)cw[1] >> 1);
    int top = 8 - (h >> 1);
    if (clear)
        FillBufferRange(b, 0);
    else if (alt)
        CopyClampedBufferRange(b, 0, I32(obj, 0x114), 0, I32(obj, 0x118));
    else
        CopyClampedBufferRange(b, 0, I32(obj, 0xec), 0, I32(obj, 0xf0));
    int row = 0;
    int bit = 0;
    for (; row < FONT_INFO(dec)[1]; row++) {
        for (int col = 0; col < FONT_INFO(dec)[0]; col++) {
            if ((u8)(*bits << bit) & 0x80)
                SetCanvasPixel(b, left + col, top + row, 1);
            if (bit == 7) {
                bit = 0;
                bits++;
            } else {
                bit++;
            }
        }
    }
    if (blend)
        CopyTilesWithDefault(b, 0x18, base << 7);
    else
        DrawGlyphWithDefault(b, 0x18, base << 7);
}
