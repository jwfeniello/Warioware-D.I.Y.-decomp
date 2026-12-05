typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 target_021a0ad0[];
extern s32 target_021a2c94;
void target_02008fe0(void *bg, int a, int b, void *src);
void target_02008fac(void *bg, int a, void *src);
void target_0200910c(void *bg, u32 x, u32 y, u32 w, u32 h, void *src);
u32 target_0200967c(void *tiles, int tx, int ty);
void target_020094f0(void *bg, u32 x, u32 y, u32 tile);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define FLAG(p, off) ((FLD(p, off, u8) >> 3) & 1)
#define PUT(x, y, tx, ty) target_020094f0(target_021a0ad0, (x), (y), target_0200967c(tiles, (tx), (ty)))

extern "C" void ov017_021f2d0c_usa_DrawSelectionFrame(u8 *self)
{
    u32 w, h, lim, x0, y0, i;
    s32 t;
    u8 *tiles = self + 0x2ad8;

    target_02008fe0(target_021a0ad0, 0, 0, self + 0x2a4c);
    if (FLD(self, 0x1cd9c, u8) == 0 && target_021a2c94 == 1) {
        target_02008fac(target_021a0ad0, 0, self + 0x2a74);
    }

    t = FLD(self, 0x1dd5c, s32) * FLD(self, 0x1dd98, s32) / 4096;
    w = (u32)(t / 8 + 2) & ~1u;
    t = FLD(self, 0x1dd60, s32) * FLD(self, 0x1dd98, s32) / 4096;
    h = (u32)(t / 8 + 2) & ~1u;
    lim = FLD(self, 0x1dddc, s32) / 8 + 2;
    if (w > lim) w = lim;
    lim = FLD(self, 0x1dde0, s32) / 8 + 2;
    if (h > lim) h = lim;

    x0 = (FLD(self, 0x1dd44, s32) / 8 + 16) - (w >> 1);
    y0 = (FLD(self, 0x1dd48, s32) / 8 + 12) - (h >> 1);
    target_0200910c(target_021a0ad0, x0, y0, w, h, self + 0x2a9c);

    if (FLAG(self, 0xb788)) {
        PUT(x0, y0, 0, 0);
        PUT(x0 + w - 1, y0, 2, 0);
        for (i = 1; i < w - 1; i++) PUT(x0 + i, y0, 1, 0);
    }
    if (FLAG(self, 0xb8f8)) {
        u32 yb = y0 + h - 1;
        PUT(x0, yb, 0, 2);
        PUT(x0 + w - 1, yb, 2, 2);
        for (i = 1; i < w - 1; i++) PUT(x0 + i, yb, 1, 2);
    }
    if (FLAG(self, 0xba68)) {
        PUT(x0, y0, 0, 0);
        PUT(x0, y0 + h - 1, 0, 2);
        for (i = 1; i < h - 1; i++) PUT(x0, y0 + i, 0, 1);
    }
    if (FLAG(self, 0xbbd8)) {
        u32 xr = x0 + w - 1;
        PUT(xr, y0, 2, 0);
        PUT(xr, y0 + h - 1, 2, 2);
        for (i = 1; i < h - 1; i++) PUT(xr, y0 + i, 2, 1);
    }
}
