/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMicrogameThumbnail main_0202c934_usa_Function
#define SetCanvasPixel target_01ff89bc
#define GetTiledPixel4bpp target_0202ccb8
#define FillCanvas target_01ff8398
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectInOrder target_02031618
#define GetObjectSize target_02030fec
#define GetObjectFrameTiles_020314c0 target_020314c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define AT(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern "C" {
void FillCanvas(void *bmp, s32 a);
void SetCanvasPixel(void *bmp, s32 x, s32 y, s32 color);
s32 GetTiledPixel4bpp(void *img, s32 x, s32 y, s32 stride);
s32 CountActiveMicrogameObjects(void *obj);
s32 GetObjectInOrder(void *obj, s32 i);
s32 GetObjectSize(void *obj, s32 id);
void *GetObjectFrameTiles_020314c0(void *obj, s32 id, u32 a, s32 b);
}

/* Draws the start of a game (`self`, a MicrogameRuntime with its rules decoded)
 * into the middle of a canvas, shrunk by `scale`: the background, with empty
 * pixels in colour 0xe, then, with `drawParts`, the objects from back to front
 * and, with `drawBorder`, a line around it. */
extern "C" void DrawMicrogameThumbnail(u8 *self, u8 *bmp, s32 drawParts, s32 drawBorder, s32 scale) {
    u8 *obj = *(u8 **)self;
    s32 w, h, x0, y0, x, y, i;

    FillCanvas(bmp, 0);
    w = 0xc0 / scale;
    h = 0x80 / scale;
    x0 = (AT(s32, bmp, 0xc) * 8 - w) / 2;
    y0 = (AT(s32, bmp, 0x10) * 8 - h) / 2;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            s32 c = GetTiledPixel4bpp(obj + 0x100, x * scale, y * scale, 0x18);
            if (c == 0) {
                c = 0xe;
            }
            SetCanvasPixel(bmp, x0 + x, y0 + y, c);
        }
    }
    if (drawParts) {
        for (i = CountActiveMicrogameObjects(obj) - 1; i >= 0; i--) {
            s32 id = GetObjectInOrder(obj, i);
            s32 size = (GetObjectSize(obj, id) + 1) << 4;
            u8 *ent = self + 0x50 + id * 0x2a14;
            void *img = GetObjectFrameTiles_020314c0(obj, id, AT(u32, ent, 0x54), 0);
            s32 cnt = size / scale;
            s32 px = AT(s32, ent, 8) / 4096 - size / 2;
            s32 py = AT(s32, ent, 0xc) / 4096 - size / 2;
            s32 q;
            volatile s32 vscale = scale;
            q = 0x100 / vscale;
            s32 rx = px % scale;
            s32 ry = py % scale;
            s32 stride = size / 8;
            s32 dx = (s16)((px + scale + 0xff) / scale - q);
            s32 dy = (s16)((py + scale + 0xff) / scale - q);
            s32 yy, xx;
            for (yy = 0; yy < cnt; yy++) {
                s32 ty = yy + dy;
                for (xx = 0; xx < cnt; xx++) {
                    s32 c = GetTiledPixel4bpp(img, xx * scale + rx, ry + yy * scale, stride);
                    if (c != 0) {
                        s32 tx = xx + dx;
                        if (tx >= 0 && ty >= 0 && tx < w && ty < h) {
                            SetCanvasPixel(bmp, x0 + dx + xx, y0 + dy + yy, c);
                        }
                    }
                }
            }
        }
    }
    if (drawBorder) {
        for (i = -1; i < w + 1; i++) {
            SetCanvasPixel(bmp, x0 + i, y0 - 1, 1);
            SetCanvasPixel(bmp, x0 + i, y0 + h, 1);
        }
        for (i = -1; i < h + 1; i++) {
            SetCanvasPixel(bmp, x0 - 1, y0 + i, 1);
            SetCanvasPixel(bmp, x0 + w, y0 + i, 1);
        }
    }
}
