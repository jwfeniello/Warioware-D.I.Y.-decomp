/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRotatedStampImage ov017_021f0180_usa_Function
#define MemCopy32 target_020955c4
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define InitCanvasSurface target_01ff82f0
#define SetEntryAnimation target_02011960
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define CopyClampedBufferRange target_01ff8488
#define GetSpriteTileNumber target_0200aa84
#define DoNothing_02009ec8 target_02009ec8
#define CopyCanvasSurface target_01ff8230
#define ReleaseImageBuffer target_01ff8364
#define LoadTwoResources target_0200136c
#define LoadAndRegisterPaletteFile target_0200b288
#define ResetWidgetListFlags target_02009e34
#define GetSpriteFrameWidth target_0200ab8c
#define FreeHeapLocked target_0200274c
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Img {
    u32 f0;
    u32 data;
    s32 f8;
    u32 fc;
    u8 pad10[0x18];
};
struct Anim {
    s16 f0;
    u8 pad2[0x16];
    u32 x18;
    u8 pad1c[0x88];
};
struct Sprite {
    u8 pad0[0xc8];
    Anim anim;
    u8 pad16c[4];
};
struct Self {
    u8 pad0[0x2520];
    s32 x2520;
    u8 pad2524[0x254c - 0x2524];
    Img o254c;
    Img o2574;
    u8 pad259c[0x2618 - 0x259c];
    s32 x2618;
    u8 pad261c[0x263c - 0x261c];
    Img o263c;
    u8 pad2664[0x49ce - 0x2664];
    s16 x49ce;
    u8 pad49d0[0xe158 - 0x49d0];
    Sprite spr;
    u8 pade2c8[0x1ddec - 0xe2c8];
    u8 x1ddec;
    u8 pad1dded[3];
    s32 x1ddf0;
    u8 pad1ddf4[0x1de08 - 0x1ddf4];
    s16 cx;
    u8 pad1de0a[2];
    s32 cy;
    u8 pad1de10[8];
    u8 flip;
    u8 pad1de19[3];
    u32 rot;
    u8 pad1de20[0x1de4c - 0x1de20];
    u8 *bufp;
    u16 w;
    u16 h;
    u8 buf[0x4000];
};

extern "C" void LoadTwoResources(void *);
extern "C" void *LoadAndRegisterPaletteFile(u32 *, u32, s32);
extern "C" void ResetWidgetListFlags(Anim *);
extern "C" s32 GetSpriteFrameWidth(Anim *);
extern "C" s32 GetSpriteTileNumber(Anim *);
extern "C" void FreeHeapLocked(void *);
extern "C" void DoNothing_02009ec8(Anim *);
extern "C" void ConstructImageBuffer(Img *);
extern "C" void DestructImageBuffer(Img *);
extern "C" void InitCanvasSurface(Img *, s32, s32);
extern "C" void CopyClampedBufferRange(Img *, s32, s32, s32, s32);
extern "C" void FillBufferRange(Img *, s32);
extern "C" void CopyCanvasSurface(Img *, Img *);
extern "C" void MemCopy32(u32, u32, s32);
extern "C" void ReleaseImageBuffer(Img *);
extern "C" s32 GetCanvasPixel(Img *, s32, s32);
extern "C" void SetCanvasPixel(Img *, s32, s32, s32);
extern "C" void SetEntryAnimation(Sprite *, s32, s32);
extern "C" void CopyTilesWithDefault(Img *, s32, s32);
extern "C" void SetControlVisibility(Sprite *, s32);

extern "C" u8 target_022052c4[];
extern "C" s32 target_021a2c94;
extern "C" u32 target_02202c94[][5];

#define IS_ALT() (target_021a2c94 == 2 || target_021a2c94 == 5)

extern "C" void BuildRotatedStampImage(Self *self, s32 arg) {
    Anim buf;
    Img b;
    Img a;
    Img c;
    u32 tmp;
    void *res;
    s32 n; s32 w; u32 sz; u16 size;

    LoadTwoResources(target_022052c4);
    tmp = 0;
    s32 idx = self->x49ce;
    res = LoadAndRegisterPaletteFile(&tmp, target_02202c94[IS_ALT() ? 1 : 0][idx], 0);
    ResetWidgetListFlags(&buf);
    buf.x18 = tmp;
    buf.f0 = self->cy * 0xb + self->cx;
    n = GetSpriteFrameWidth(&buf);
    size = (0x200 - n) << 1;
    w = GetSpriteTileNumber(&buf);
    if (res != 0) FreeHeapLocked(res);
    if (n == 0) {
        DoNothing_02009ec8(&buf);
        return;
    }
    DoNothing_02009ec8(&buf);
    ConstructImageBuffer(&b);
    ConstructImageBuffer(&a);
    sz = (u32)size >> 3;
    InitCanvasSurface(&b, sz, sz);
    InitCanvasSurface(&a, sz, sz);
    CopyClampedBufferRange(&a, 0, self->x2618, w << 8, a.f8);
    if (self->x49ce == 4 - (IS_ALT() ? 0 : 1)) {
        CopyClampedBufferRange(&a, 0, self->x2520 + 4, (self->cy * 0xb + self->cx) << 11, a.f8);
    }
    self->w = 0x10;
    self->h = 0x10;
    self->bufp = self->buf;
    FillBufferRange(&self->o2574, 0);
    self->w = size;
    self->h = size;
    self->bufp = self->buf;

    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        CopyCanvasSurface(&b, &a);
        break;
    case 0x30:
        for (s32 x = 0; x < 4; x++) {
            MemCopy32(a.data + (x << 7), b.data + x * 0xc0, 0x80);
            MemCopy32(a.data + 0x200 + (x << 6), b.data + 0x80 + x * 0xc0, 0x40);
        }
        for (s32 x = 0; x < 2; x++) {
            MemCopy32(a.data + 0x300 + (x << 7), b.data + 0x300 + x * 0xc0, 0x80);
            MemCopy32(a.data + 0x400 + (x << 6), b.data + 0x380 + x * 0xc0, 0x40);
        }
        break;
    case 0x80:
        for (s32 x = 0; x < 8; x++) {
            MemCopy32(a.data + (x << 8), b.data + (x << 9), 0x100);
            MemCopy32(a.data + 0x800 + (x << 8), b.data + 0x100 + (x << 9), 0x100);
            MemCopy32(a.data + 0x1000 + (x << 8), b.data + 0x1000 + (x << 9), 0x100);
            MemCopy32(a.data + 0x1800 + (x << 8), b.data + 0x1100 + (x << 9), 0x100);
        }
        break;
    }

    ReleaseImageBuffer(&self->o263c);
    InitCanvasSurface(&self->o263c, sz, sz);
    switch (self->rot) {
    case 0: {
        s32 m = size - 1;
        { s32 x; u8 *row;
        for (s32 y = 0; y < size; y++) {
            row = self->buf + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&b, self->flip ? m - x : x, y);
                row[x] = v;
                SetCanvasPixel(&self->o263c, x, y, v);
            }
        } }
        break;
    }
    case 1: {
        s32 x;
        s32 m = size - 1;
        for (s32 y = 0; y < size; y++) {
            u8 *row = self->buf + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&b, self->flip ? m - y : y, m - x);
                row[x] = v;
                SetCanvasPixel(&self->o263c, x, y, v);
            }
        }
        break;
    }
    case 2: {
        s32 x;
        s32 m = size - 1;
        for (s32 y = 0; y < size; y++) {
            u8 *row = self->buf + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&b, self->flip ? x : m - x, m - y);
                row[x] = v;
                SetCanvasPixel(&self->o263c, x, y, v);
            }
        }
        break;
    }
    case 3: {
        s32 m = size - 1;
        { s32 x; u8 *row;
        for (s32 y = 0; y < size; y++) {
            row = self->buf + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&b, self->flip ? y : m - y, x);
                row[x] = v;
                SetCanvasPixel(&self->o263c, x, y, v);
            }
        } }
        break;
    }
    }
    CopyCanvasSurface(&b, &self->o263c);

    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        break;
    case 0x30:
        for (s32 x = 0; x < 4; x++) {
            MemCopy32(b.data + x * 0xc0, self->o263c.data + (x << 7), 0x80);
            MemCopy32(b.data + 0x80 + x * 0xc0, self->o263c.data + 0x200 + (x << 6), 0x40);
        }
        for (s32 x = 0; x < 2; x++) {
            MemCopy32(b.data + 0x300 + x * 0xc0, self->o263c.data + 0x300 + (x << 7), 0x80);
            MemCopy32(b.data + 0x380 + x * 0xc0, self->o263c.data + 0x400 + (x << 6), 0x40);
        }
        break;
    case 0x80:
        for (s32 x = 0; x < 8; x++) {
            MemCopy32(b.data + (x << 9), self->o263c.data + (x << 8), 0x100);
            MemCopy32(b.data + 0x100 + (x << 9), self->o263c.data + 0x800 + (x << 8), 0x100);
            MemCopy32(b.data + 0x1000 + (x << 9), self->o263c.data + 0x1000 + (x << 8), 0x100);
            MemCopy32(b.data + 0x1100 + (x << 9), self->o263c.data + 0x1800 + (x << 8), 0x100);
        }
        break;
    }

    switch (self->w) {
    case 0x10: SetEntryAnimation(&self->spr, 0, 0); break;
    case 0x20: SetEntryAnimation(&self->spr, 0, 1); break;
    case 0x30: SetEntryAnimation(&self->spr, 0, 2); break;
    case 0x40: SetEntryAnimation(&self->spr, 0, 3); break;
    case 0x80: SetEntryAnimation(&self->spr, 0, 4); break;
    }
    CopyTilesWithDefault(&self->o263c, 0x28, GetSpriteTileNumber(&self->spr.anim) << 7);
    SetControlVisibility(&self->spr, self->o263c.fc >= 3 ? 1 : 0);
    ReleaseImageBuffer(&b);
    InitCanvasSurface(&b, 2, 2);
    if (self->x49ce == 4 - (IS_ALT() ? 0 : 1)) {
        ConstructImageBuffer(&c);
        InitCanvasSurface(&c, 8, 0xb0);
        CopyClampedBufferRange(&c, 0, self->x2520 + 4, 0, 0xb000);
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                SetCanvasPixel(&b, x, y, GetCanvasPixel(&c, x << 2, ((self->cy * 0xb + self->cx) << 6) + (y << 2)));
            }
        } }
        DestructImageBuffer(&c);
    } else {
        s32 cx = self->cx << 4;
        s32 cy = self->cy << 4;
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                SetCanvasPixel(&b, x, y, GetCanvasPixel(&self->o254c, x + cx, y + cy));
            }
        } }
    }
    switch (self->rot) {
    case 0: {
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&b, self->flip ? 0xf - x : x, y);
                SetCanvasPixel(&self->o2574, x + 8, y + 8, t);
            }
        } }
        break;
    }
    case 1: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&b, self->flip ? 0xf - y : y, 0xf - x);
                SetCanvasPixel(&self->o2574, x + 8, y + 8, t);
            }
        }
        break;
    }
    case 2: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&b, self->flip ? x : 0xf - x, 0xf - y);
                SetCanvasPixel(&self->o2574, x + 8, y + 8, t);
            }
        }
        break;
    }
    case 3: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&b, self->flip ? y : 0xf - y, x);
                SetCanvasPixel(&self->o2574, x + 8, y + 8, t);
            }
        }
        break;
    }
    }
    self->x1ddec = 1;
    self->x1ddf0 = arg;
    DestructImageBuffer(&a);
    DestructImageBuffer(&b);
}
