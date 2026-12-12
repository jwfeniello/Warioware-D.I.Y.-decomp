/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadStampSheetAndRenderIcons ov017_021f2358_usa_Function
#define InitCanvasSurface target_01ff82f0
#define GetCanvasPixel target_01ff8a38
#define SetControlVisibility target_0200ea20
#define LoadTwoResources target_0200136c
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define CopyClampedBufferRange target_01ff8488
#define SetCanvasPixel target_01ff89bc
#define CopyTilesWithDefault target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void LoadTwoResources(void *p);
void ReleaseImageBuffer(u8 *bg);
void LoadCanvasCharFileWithFormat(u8 *bg, u32 v, int a, int b);
void ConstructImageBuffer(void *bg);
void DestructImageBuffer(void *bg);
void InitCanvasSurface(void *bg, int a, int b);
void CopyClampedBufferRange(void *bg, int a, u8 *data, int b, int c);
int GetCanvasPixel(void *bg, int x, int y);
void SetCanvasPixel(u8 *bg, int x, int y, int v);
void CopyTilesWithDefault(u8 *bg, int a, int b);
void SetControlVisibility(u8 *btn, int enable);
int GetSpriteTileNumber(u8 *p);

extern int target_021a2c94;
extern u8 target_022052c4[];
extern u8 target_02202c44[];
}

#pragma always_inline on
static inline int IsMode2() { return target_021a2c94 == 2 || target_021a2c94 == 5; }
#define MODE2 IsMode2()
#define SEL (*(s16 *)(self + 0x49ce))
#define ROW (*(s32 *)(self + 0x1de10))

#define BODY(GETV)                                                            \
    for (i = 0; i < 11; i++) {                                                \
        u8 *bg = self + 0x2894 + i * 0x28;                                    \
                                                                               \
                                                                              \
        InitCanvasSurface(bg, 2, 2);                                            \
        for (y = 0; y < 16; y++) {                                            \
            for (x = 0; x < 16; x++) {                                        \
                int v = GETV;                                                 \
                if (v == 0)                                                   \
                    v = 0xe;                                                  \
                SetCanvasPixel(bg, x, y, v);                                 \
            }                                                                 \
        }                                                                     \
        btn = self + 0x7ce4 + i * 0x174;                                      \
        SetControlVisibility(btn, 1);                                              \
        CopyTilesWithDefault(bg, 0x38, GetSpriteTileNumber(btn + 0xc8) << 7);          \
    }

struct Bit { u8 b : 1; };
#define SETBIT(off, v) ((Bit *)(self + off))->b = (v)

extern "C" void LoadStampSheetAndRenderIcons(u8 *self)
{
    int x, y, i;
    u8 *btn;

    LoadTwoResources(target_022052c4);
    ReleaseImageBuffer(self + 0x254c);
    {
        int sel = SEL;
        LoadCanvasCharFileWithFormat(self + 0x254c, ((u32 (*)[5])target_02202c44)[MODE2][sel], 0, 0);
    }
    if (SEL == 4 - (MODE2 ? 0 : 1)) {
        s32 loc[10];
        ConstructImageBuffer(loc);
        InitCanvasSurface(loc, 8, 0xb0);
        CopyClampedBufferRange(loc, 0, *(u8 **)(self + 0x2520) + 4, 0, 0xb000);
        BODY(GetCanvasPixel(loc, x << 2, ((ROW * 11 + i) << 6) + (y << 2)));
        DestructImageBuffer(loc);
    } else {
        int x, y, i; u8 *btn;
        BODY(GetCanvasPixel(self + 0x254c, x + (i << 4), y + (ROW << 4)));
    }
    SETBIT(0xaaa4, *(u32 *)(self + 0x255c) >= 4);
    SETBIT(0xac14, *(u32 *)(self + 0x255c) >= 4);
    if (MODE2)
        SetControlVisibility(self + 0x8428, SEL != 3);
}
