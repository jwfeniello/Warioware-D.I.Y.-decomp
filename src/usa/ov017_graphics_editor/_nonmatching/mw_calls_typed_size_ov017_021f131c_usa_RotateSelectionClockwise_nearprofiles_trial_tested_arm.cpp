/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RotateSelectionBuffer ov017_021f131c_usa_RotateSelectionClockwise_v0
#define AllocWithFlags target_02002730
#define Copy32 target_02095540
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Selection {
    u8 pad[0x1dda0];
    int x0, y0, x1, y1;
    u8 pad2[160];
    u16 width, height;
    u8 pixels[1];
};

extern "C" {
u8 *AllocWithFlags(int, int);
void Copy32(u8 *, u8 *, int), FreeHeapLocked(u8 *);
}

extern "C" void RotateSelectionBuffer(Selection *s) {
    int w = s->width, h = s->height;
    int bytes = ((h * w + 3) / 4) * 4;
    u8 *dst = AllocWithFlags(bytes, 0);
    u8 *pixels = s->pixels;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            (dst + ((x + 1) * h - y))[-1] = (pixels + y * w)[x];
    s->width = h;
    s->height = w;
    int cx = s->x0 + s->x1 + 1, cy = s->y0 + s->y1 + 1;
    cx = cx >= 0 ? cx / 2 : (cx - 1) / 2;
    cy = cy >= 0 ? cy / 2 : (cy - 1) / 2;
    s->x0 = cx - ((unsigned)s->width >> 1);
    s->y0 = cy - ((unsigned)s->height >> 1);
    s->x1 = s->x0 + s->width - 1;
    s->y1 = s->y0 + s->height - 1;
    Copy32(dst, s->pixels, bytes);
    FreeHeapLocked(dst);
}
