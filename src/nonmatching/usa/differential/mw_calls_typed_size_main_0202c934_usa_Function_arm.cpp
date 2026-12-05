typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define AT(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern "C" {
void target_01ff8398(void *bmp, s32 a);
void target_01ff89bc(void *bmp, s32 x, s32 y, s32 color);
s32 target_0202ccb8(void *img, s32 x, s32 y, s32 stride);
s32 target_020313b4(void *obj);
s32 target_02031618(void *obj, s32 i);
s32 target_02030fec(void *obj, s32 id);
void *target_020314c0(void *obj, s32 id, u32 a, s32 b);
}

extern "C" void main_0202c934_usa_Function(u8 *self, u8 *bmp, s32 drawParts, s32 drawBorder, s32 scale) {
    u8 *obj = *(u8 **)self;
    s32 w, h, x0, y0, x, y, i;

    target_01ff8398(bmp, 0);
    w = 0xc0 / scale;
    h = 0x80 / scale;
    x0 = (AT(s32, bmp, 0xc) * 8 - w) / 2;
    y0 = (AT(s32, bmp, 0x10) * 8 - h) / 2;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            s32 c = target_0202ccb8(obj + 0x100, x * scale, y * scale, 0x18);
            if (c == 0) {
                c = 0xe;
            }
            target_01ff89bc(bmp, x0 + x, y0 + y, c);
        }
    }
    if (drawParts) {
        for (i = target_020313b4(obj) - 1; i >= 0; i--) {
            s32 id = target_02031618(obj, i);
            s32 size = (target_02030fec(obj, id) + 1) << 4;
            u8 *ent = self + 0x50 + id * 0x2a14;
            void *img = target_020314c0(obj, id, AT(u32, ent, 0x54), 0);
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
                    s32 c = target_0202ccb8(img, xx * scale + rx, ry + yy * scale, stride);
                    if (c != 0) {
                        s32 tx = xx + dx;
                        if (tx >= 0 && ty >= 0 && tx < w && ty < h) {
                            target_01ff89bc(bmp, x0 + dx + xx, y0 + dy + yy, c);
                        }
                    }
                }
            }
        }
    }
    if (drawBorder) {
        for (i = -1; i < w + 1; i++) {
            target_01ff89bc(bmp, x0 + i, y0 - 1, 1);
            target_01ff89bc(bmp, x0 + i, y0 + h, 1);
        }
        for (i = -1; i < h + 1; i++) {
            target_01ff89bc(bmp, x0 - 1, y0 + i, 1);
            target_01ff89bc(bmp, x0 + w, y0 + i, 1);
        }
    }
}
