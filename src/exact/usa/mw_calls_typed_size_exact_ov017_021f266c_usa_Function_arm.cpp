/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderTextStampGlyphs ov017_021f266c_usa_Function
#define SetControlVisibility target_0200ea20
#define NNS_G2dFontFindGlyphIndex target_0208a018
#define NNS_G2dFontGetCharWidthsFromIndex target_0208a060
#define GetMessageString target_0200c3cc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define SetCanvasPixel target_01ff89bc
#define CopyTilesWithDefault target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define GetFrameData target_021f1290
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

typedef int (*DecodeFn)(u8 **p);

extern "C" {
u8 *GetMessageString(void *msg, int id);
void InitCanvasSurface(u8 *bg, int a, int b);
void FillBufferRange(u8 *bg, int v);
void SetCanvasPixel(u8 *bg, int x, int y, int v);
void CopyTilesWithDefault(u8 *bg, int a, int b);
void SetControlVisibility(u8 *btn, int enable);
int GetSpriteTileNumber(u8 *p);
int NNS_G2dFontFindGlyphIndex(u8 *font, int code);
s8 *NNS_G2dFontGetCharWidthsFromIndex(u8 *font, int glyph);
u8 *GetFrameData(u8 *font, int glyph);

extern u8 target_021a2760[];
}

#define FONT font
#define DECODE(pp) ((*(DecodeFn *)(FONT + 4))(pp))
#define INFO (*(u8 **)(*(u8 **)FONT + 8))
struct Bg { u8 b[0x28]; };
#define BG (((Bg *)(self + 0x2894))[k].b)

extern "C" void RenderTextStampGlyphs(u8 *self)
{
    u8 *font; u8 *p;
    int j, k, i, dx, dy;

    p = GetMessageString(target_021a2760, *(s16 *)(self + 0x51fa) + 0xe001d);
    font = self + 0x250c;
    for (j = 0; j < *(s32 *)(self + 0x1de28); j++) {
        for (k = 0; k < 11; k++)
            DECODE(&p);
        p++;
    }
    dx = (16 - INFO[0]) / 2;
    dy = 16 - INFO[1];
    for (k = 0; k < 11; k++) {
        int x0;
        u8 *btn;
        int g;
        u8 *bits;
        InitCanvasSurface(self + 0x2894 + k * 0x28, 2, 2);
        while (*p == 0xa)
            p++;
        if ((p[0] == 0xe3 && p[1] == 0x80 && p[2] == 0x80) || p[0] == 0x20) {
            SetControlVisibility(self + 0x7ce4 + k * 0x174, 0);
            NNS_G2dFontFindGlyphIndex(FONT, DECODE(&p));
            continue;
        }
        btn = self + 0x7ce4 + k * 0x174;
        SetControlVisibility(btn, 1);
        g = NNS_G2dFontFindGlyphIndex(FONT, DECODE(&p));
        bits = GetFrameData(FONT, g);
        if (g == 0xffff || bits == 0) {
            SetControlVisibility(btn, 0);
            continue;
        }
        {
            int gw = NNS_G2dFontGetCharWidthsFromIndex(FONT, g)[2];
            int ox = NNS_G2dFontGetCharWidthsFromIndex(FONT, g)[0] + (16 - gw) / 2;
            int y, bit;
            FillBufferRange(BG, 0);
            x0 = ox + dx;
            
            for (y = 0, bit = 0; y < INFO[1]; y++) {
                for (j = 0; j < INFO[0]; j++) {
                    if ((u8)(*bits << bit) & 0x80)
                        SetCanvasPixel(BG, j + x0, dy + y, 1);
                    if (bit == 7) {
                        bit = 0;
                        bits++;
                    } else {
                        bit++;
                    }
                }
            }
            CopyTilesWithDefault(self + 0x2894 + k * 0x28, 0x38, GetSpriteTileNumber(btn + 0xc8) << 7);
        }
    }
}
