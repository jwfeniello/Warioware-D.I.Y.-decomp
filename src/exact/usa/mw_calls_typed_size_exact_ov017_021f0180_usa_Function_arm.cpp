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

extern "C" void target_0200136c(void *);
extern "C" void *target_0200b288(u32 *, u32, s32);
extern "C" void target_02009e34(Anim *);
extern "C" s32 target_0200ab8c(Anim *);
extern "C" s32 target_0200aa84(Anim *);
extern "C" void target_0200274c(void *);
extern "C" void target_02009ec8(Anim *);
extern "C" void target_01ff81c4(Img *);
extern "C" void target_01ff81fc(Img *);
extern "C" void target_01ff82f0(Img *, s32, s32);
extern "C" void target_01ff8488(Img *, s32, s32, s32, s32);
extern "C" void target_01ff8398(Img *, s32);
extern "C" void target_01ff8230(Img *, Img *);
extern "C" void target_020955c4(u32, u32, s32);
extern "C" void target_01ff8364(Img *);
extern "C" s32 target_01ff8a38(Img *, s32, s32);
extern "C" void target_01ff89bc(Img *, s32, s32, s32);
extern "C" void target_02011960(Sprite *, s32, s32);
extern "C" void target_01ff87cc(Img *, s32, s32);
extern "C" void target_0200ea20(Sprite *, s32);

extern "C" u8 target_022052c4[];
extern "C" s32 target_021a2c94;
extern "C" u32 target_02202c94[][5];

#define IS_ALT() (target_021a2c94 == 2 || target_021a2c94 == 5)

extern "C" void ov017_021f0180_usa_Function(Self *self, s32 arg) {
    Anim buf;
    Img b;
    Img a;
    Img c;
    u32 tmp;
    void *res;
    s32 n; s32 w; u32 sz; u16 size;

    target_0200136c(target_022052c4);
    tmp = 0;
    s32 idx = self->x49ce;
    res = target_0200b288(&tmp, target_02202c94[IS_ALT() ? 1 : 0][idx], 0);
    target_02009e34(&buf);
    buf.x18 = tmp;
    buf.f0 = self->cy * 0xb + self->cx;
    n = target_0200ab8c(&buf);
    size = (0x200 - n) << 1;
    w = target_0200aa84(&buf);
    if (res != 0) target_0200274c(res);
    if (n == 0) {
        target_02009ec8(&buf);
        return;
    }
    target_02009ec8(&buf);
    target_01ff81c4(&b);
    target_01ff81c4(&a);
    sz = (u32)size >> 3;
    target_01ff82f0(&b, sz, sz);
    target_01ff82f0(&a, sz, sz);
    target_01ff8488(&a, 0, self->x2618, w << 8, a.f8);
    if (self->x49ce == 4 - (IS_ALT() ? 0 : 1)) {
        target_01ff8488(&a, 0, self->x2520 + 4, (self->cy * 0xb + self->cx) << 11, a.f8);
    }
    self->w = 0x10;
    self->h = 0x10;
    self->bufp = self->buf;
    target_01ff8398(&self->o2574, 0);
    self->w = size;
    self->h = size;
    self->bufp = self->buf;

    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        target_01ff8230(&b, &a);
        break;
    case 0x30:
        for (s32 x = 0; x < 4; x++) {
            target_020955c4(a.data + (x << 7), b.data + x * 0xc0, 0x80);
            target_020955c4(a.data + 0x200 + (x << 6), b.data + 0x80 + x * 0xc0, 0x40);
        }
        for (s32 x = 0; x < 2; x++) {
            target_020955c4(a.data + 0x300 + (x << 7), b.data + 0x300 + x * 0xc0, 0x80);
            target_020955c4(a.data + 0x400 + (x << 6), b.data + 0x380 + x * 0xc0, 0x40);
        }
        break;
    case 0x80:
        for (s32 x = 0; x < 8; x++) {
            target_020955c4(a.data + (x << 8), b.data + (x << 9), 0x100);
            target_020955c4(a.data + 0x800 + (x << 8), b.data + 0x100 + (x << 9), 0x100);
            target_020955c4(a.data + 0x1000 + (x << 8), b.data + 0x1000 + (x << 9), 0x100);
            target_020955c4(a.data + 0x1800 + (x << 8), b.data + 0x1100 + (x << 9), 0x100);
        }
        break;
    }

    target_01ff8364(&self->o263c);
    target_01ff82f0(&self->o263c, sz, sz);
    switch (self->rot) {
    case 0: {
        s32 m = size - 1;
        { s32 x; u8 *row;
        for (s32 y = 0; y < size; y++) {
            row = self->buf + y * size;
            for (x = 0; x < size; x++) {
                u8 v = target_01ff8a38(&b, self->flip ? m - x : x, y);
                row[x] = v;
                target_01ff89bc(&self->o263c, x, y, v);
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
                u8 v = target_01ff8a38(&b, self->flip ? m - y : y, m - x);
                row[x] = v;
                target_01ff89bc(&self->o263c, x, y, v);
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
                u8 v = target_01ff8a38(&b, self->flip ? x : m - x, m - y);
                row[x] = v;
                target_01ff89bc(&self->o263c, x, y, v);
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
                u8 v = target_01ff8a38(&b, self->flip ? y : m - y, x);
                row[x] = v;
                target_01ff89bc(&self->o263c, x, y, v);
            }
        } }
        break;
    }
    }
    target_01ff8230(&b, &self->o263c);

    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        break;
    case 0x30:
        for (s32 x = 0; x < 4; x++) {
            target_020955c4(b.data + x * 0xc0, self->o263c.data + (x << 7), 0x80);
            target_020955c4(b.data + 0x80 + x * 0xc0, self->o263c.data + 0x200 + (x << 6), 0x40);
        }
        for (s32 x = 0; x < 2; x++) {
            target_020955c4(b.data + 0x300 + x * 0xc0, self->o263c.data + 0x300 + (x << 7), 0x80);
            target_020955c4(b.data + 0x380 + x * 0xc0, self->o263c.data + 0x400 + (x << 6), 0x40);
        }
        break;
    case 0x80:
        for (s32 x = 0; x < 8; x++) {
            target_020955c4(b.data + (x << 9), self->o263c.data + (x << 8), 0x100);
            target_020955c4(b.data + 0x100 + (x << 9), self->o263c.data + 0x800 + (x << 8), 0x100);
            target_020955c4(b.data + 0x1000 + (x << 9), self->o263c.data + 0x1000 + (x << 8), 0x100);
            target_020955c4(b.data + 0x1100 + (x << 9), self->o263c.data + 0x1800 + (x << 8), 0x100);
        }
        break;
    }

    switch (self->w) {
    case 0x10: target_02011960(&self->spr, 0, 0); break;
    case 0x20: target_02011960(&self->spr, 0, 1); break;
    case 0x30: target_02011960(&self->spr, 0, 2); break;
    case 0x40: target_02011960(&self->spr, 0, 3); break;
    case 0x80: target_02011960(&self->spr, 0, 4); break;
    }
    target_01ff87cc(&self->o263c, 0x28, target_0200aa84(&self->spr.anim) << 7);
    target_0200ea20(&self->spr, self->o263c.fc >= 3 ? 1 : 0);
    target_01ff8364(&b);
    target_01ff82f0(&b, 2, 2);
    if (self->x49ce == 4 - (IS_ALT() ? 0 : 1)) {
        target_01ff81c4(&c);
        target_01ff82f0(&c, 8, 0xb0);
        target_01ff8488(&c, 0, self->x2520 + 4, 0, 0xb000);
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                target_01ff89bc(&b, x, y, target_01ff8a38(&c, x << 2, ((self->cy * 0xb + self->cx) << 6) + (y << 2)));
            }
        } }
        target_01ff81fc(&c);
    } else {
        s32 cx = self->cx << 4;
        s32 cy = self->cy << 4;
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                target_01ff89bc(&b, x, y, target_01ff8a38(&self->o254c, x + cx, y + cy));
            }
        } }
    }
    switch (self->rot) {
    case 0: {
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                u8 t = target_01ff8a38(&b, self->flip ? 0xf - x : x, y);
                target_01ff89bc(&self->o2574, x + 8, y + 8, t);
            }
        } }
        break;
    }
    case 1: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = target_01ff8a38(&b, self->flip ? 0xf - y : y, 0xf - x);
                target_01ff89bc(&self->o2574, x + 8, y + 8, t);
            }
        }
        break;
    }
    case 2: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = target_01ff8a38(&b, self->flip ? x : 0xf - x, 0xf - y);
                target_01ff89bc(&self->o2574, x + 8, y + 8, t);
            }
        }
        break;
    }
    case 3: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = target_01ff8a38(&b, self->flip ? y : 0xf - y, x);
                target_01ff89bc(&self->o2574, x + 8, y + 8, t);
            }
        }
        break;
    }
    }
    self->x1ddec = 1;
    self->x1ddf0 = arg;
    target_01ff81fc(&a);
    target_01ff81fc(&b);
}
