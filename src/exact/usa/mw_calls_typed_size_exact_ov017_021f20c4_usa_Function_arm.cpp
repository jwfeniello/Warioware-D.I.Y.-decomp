/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderStampListIcons ov017_021f20c4_usa_Function
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define InitCanvasSurface target_01ff82f0
#define CopyTilesWithDefault target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define GetTiledPixel4bpp target_0202ccb8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void InitCanvasSurface(u8 *bg, int a, int b);
int GetCanvasPixel(u8 *bg, int x, int y);
void SetCanvasPixel(u8 *bg, int x, int y, int v);
void CopyTilesWithDefault(u8 *bg, int a, int b);
int GetSpriteTileNumber(u8 *p);
int GetTiledPixel4bpp(u8 *img, int x, int y, int d);

extern int target_021a2c94;
}

struct Obj { u8 pad[0xc8]; u8 f[0xac]; };

#define K ((target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2)
#define ROW (*(u32 *)(self + 0x1ddf4))
#define HALF (*(u32 *)(self + 0x2534))

#define BODY(GETA)                                                            \
    do {                                                \
        u8 *bg = self + 0x2664 + i * 0x28;                                    \
        int x, y;                                                             \
        InitCanvasSurface(bg, 2, 2);                                            \
        for (y = 0; y < 16; y++) {                                            \
            for (x = 0; x < 16; x++) {                                        \
                int a = GETA;                                                 \
                int c = GetCanvasPixel(self + 0x2524, x + 0xf0,              \
                                        y + (int)(ROW << 4));                 \
                if (c == 0xe) {                                               \
                    if (a == 0)                                               \
                        a = 0xe;                                              \
                    SetCanvasPixel(bg, x, y, a);                             \
                } else {                                                      \
                    SetCanvasPixel(bg, x, y, c);                             \
                }                                                             \
            }                                                                 \
        }                                                                     \
        CopyTilesWithDefault(bg, 0x38,                                             \
                        GetSpriteTileNumber(&((Obj *)(self + 0x6634) + i)->f[0]) << 7); \
    } while (++i < 14);

extern "C" void RenderStampListIcons(u8 *self)
{
    int i;
    int k = K;

    i = 0;
    if (ROW < (HALF >> 1) - k) {
        BODY(GetCanvasPixel(self + 0x2524, x + (i << 4), y + (int)(ROW << 4)));
    } else {
        BODY(GetTiledPixel4bpp(*(u8 **)(self + 0x251c) +
                                 ((ROW - ((HALF >> 1) - K)) * 14 + i) * 128 + 4,
                             x, y, 2));
    }
}
