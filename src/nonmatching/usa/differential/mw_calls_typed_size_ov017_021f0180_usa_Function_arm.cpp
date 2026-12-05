typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define F(base, type, off) (*(type *)((u8 *)(base) + (off)))

extern "C" void target_0200136c(void *);
extern "C" void *target_0200b288(void *, u32, s32);
extern "C" void target_02009e34(void *);
extern "C" s32 target_0200ab8c(void *, s32, s32);
extern "C" s32 target_0200aa84(void *, s32, s32);
extern "C" void target_0200274c(void *);
extern "C" void target_02009ec8(void *);
extern "C" void target_01ff81c4(void *);
extern "C" void target_01ff81fc(void *);
extern "C" void target_01ff82f0(void *, s32, s32);
extern "C" void target_01ff8488(void *, s32, s32, s32, s32);
extern "C" void target_01ff8398(void *, s32);
extern "C" void target_01ff8230(void *, void *);
extern "C" void target_020955c4(u32, u32, s32, u32);
extern "C" void target_01ff8364(void *);
extern "C" s32 target_01ff8a38(void *, s32, s32);
extern "C" void target_01ff89bc(void *, s32, s32, s32);
extern "C" void target_02011960(void *, s32, s32);
extern "C" void target_01ff87cc(void *, s32, s32);
extern "C" void target_0200ea20(void *, s32);

extern "C" u8 target_022052c4[];
extern "C" s32 target_021a2c94;
extern "C" u8 target_02202c94[];

struct Frame {
    u32 tmp;
    u8 c[0x28];
    u8 a[0x28];
    u8 b[0x28];
    u8 buf[0xA4];
};

#define IS_ALT() (target_021a2c94 == 2 || target_021a2c94 == 5)
#define CELL(self) (F(h, s32, 0x0C) * 0xB + F(h, s16, 0x08))

extern "C" void ov017_021f0180_usa_Function(u8 *self, s32 arg) {
    Frame f;
    u8 *h = self + 0x1DE00;
    void *res;
    s32 n, w, sz, x, y, v;
    s32 flip, cell, left;
    u32 r3v;
    u16 size;

    target_0200136c(target_022052c4);
    f.tmp = 0;
    res = target_0200b288(&f.tmp, F(target_02202c94 + (IS_ALT() ? 1 : 0) * 0x14, u32, F(self, s16, 0x49CE) * 4), 0);
    target_02009e34(f.buf);
    F(f.buf, u32, 0x18) = f.tmp;
    cell = CELL(self);
    F(f.buf, s16, 0) = (s16)cell;
    n = target_0200ab8c(f.buf, 0, cell);
    size = (u16)((0x200 - n) << 1);
    w = target_0200aa84(f.buf, 0, cell);
    if (res != 0) target_0200274c(res);
    target_02009ec8(f.buf);
    if (n == 0) return;
    target_01ff81c4(f.b);
    target_01ff81c4(f.a);
    sz = size >> 3;
    target_01ff82f0(f.b, sz, sz);
    target_01ff82f0(f.a, sz, sz);
    target_01ff8488(f.a, 0, F(self, s32, 0x2618), w << 8, F(f.a, s32, 8));
    if (F(self, s16, 0x49CE) == 4 - (IS_ALT() ? 0 : 1)) {
        target_01ff8488(f.a, 0, F(self, s32, 0x2520) + 4, cell << 11, F(f.a, s32, 8));
    }
    F(h, u16, 0x50) = 0x10;
    F(h, u16, 0x52) = 0x10;
    F(h, u8 *, 0x4C) = h + 0x54;
    target_01ff8398(self + 0x2574, 0);
    F(h, u16, 0x50) = size;
    F(h, u16, 0x52) = size;
    F(h, u8 *, 0x4C) = h + 0x54;

    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        target_01ff8230(f.b, f.a);
        break;
    case 0x30:
        for (x = 0; x < 4; x++) {
            target_020955c4(F(f.a, u32, 4) + (x << 7), F(f.b, u32, 4) + x * 0xC0, 0x80, (u32)(self + 0x174));
            target_020955c4(F(f.a, u32, 4) + 0x200 + (x << 6), F(f.b, u32, 4) + 0x80 + x * 0xC0, 0x40, (u32)(self + 0x174));
        }
        for (x = 0; x < 2; x++) {
            target_020955c4(F(f.a, u32, 4) + 0x300 + (x << 7), F(f.b, u32, 4) + 0x300 + x * 0xC0, 0x80, F(f.a, u32, 4) + 0x300);
            target_020955c4(F(f.a, u32, 4) + 0x400 + (x << 6), F(f.b, u32, 4) + 0x380 + x * 0xC0, 0x40, F(f.a, u32, 4) + 0x300);
        }
        break;
    case 0x80:
        for (x = 0; x < 8; x++) {
            target_020955c4(F(f.a, u32, 4) + (x << 8), F(f.b, u32, 4) + (x << 9), 0x100, (u32)(self + 0x174));
            target_020955c4(F(f.a, u32, 4) + 0x800 + (x << 8), F(f.b, u32, 4) + 0x100 + (x << 9), 0x100, (u32)(self + 0x174));
            target_020955c4(F(f.a, u32, 4) + 0x1000 + (x << 8), F(f.b, u32, 4) + 0x1000 + (x << 9), 0x100, (u32)(self + 0x174));
            target_020955c4(F(f.a, u32, 4) + 0x1800 + (x << 8), F(f.b, u32, 4) + 0x1100 + (x << 9), 0x100, (u32)(self + 0x174));
        }
        break;
    }

    target_01ff8364(self + 0x263C);
    target_01ff82f0(self + 0x263C, sz, sz);
#define LOOP_A(X, Y)             for (y = 0; y < size; y++) {                 u8 *row = h + 0x54 + y * size;                 for (x = 0; x < size; x++) {                     v = target_01ff8a38(f.b, X, Y);                     row[x] = (u8)v;                     target_01ff89bc(self + 0x263C, x, y, (u8)v);                 }             }
    {
        s32 m = size - 1;
        switch (F(h, s32, 0x1C)) {
        case 0: LOOP_A(F(h, u8, 0x18) ? m - x : x, y) break;
        case 1: LOOP_A(F(h, u8, 0x18) ? m - y : y, m - x) break;
        case 2: LOOP_A(F(h, u8, 0x18) ? x : m - x, m - y) break;
        case 3: LOOP_A(F(h, u8, 0x18) ? y : m - y, x)
            break;
        }
        if ((u32)F(h, s32, 0x1C) <= 3 && size > 0) {
            left = m;
            r3v = h[0x54 + m * size + m];
        } else {
            left = sz;
            r3v = size == 0x30 ? F(f.a, u32, 4) + 0x300 : (u32)(self + 0x174);
        }
    }
    target_01ff8230(f.b, self + 0x263C);

    switch (size) {
    case 0x30:
        for (x = 0; x < 4; x++) {
            target_020955c4(F(f.b, u32, 4) + x * 0xC0, F(self, u32, 0x2640) + (x << 7), 0x80, r3v);
            r3v = F(f.b, u32, 4) + 0x80;
            target_020955c4(r3v + x * 0xC0, F(self, u32, 0x2640) + 0x200 + (x << 6), 0x40, r3v);
        }
        for (x = 0; x < 2; x++) {
            r3v = F(f.b, u32, 4) + 0x300;
            target_020955c4(r3v + x * 0xC0, F(self, u32, 0x2640) + 0x300 + (x << 7), 0x80, r3v);
            r3v = F(f.b, u32, 4) + 0x380;
            target_020955c4(r3v + x * 0xC0, F(self, u32, 0x2640) + 0x400 + (x << 6), 0x40, r3v);
        }
        break;
    case 0x80:
        for (x = 0; x < 8; x++) {
            target_020955c4(F(f.b, u32, 4) + (x << 9), F(self, u32, 0x2640) + (x << 8), 0x100, r3v);
            r3v = F(f.b, u32, 4) + 0x100;
            target_020955c4(r3v + (x << 9), F(self, u32, 0x2640) + 0x800 + (x << 8), 0x100, r3v);
            target_020955c4(F(f.b, u32, 4) + 0x1000 + (x << 9), F(self, u32, 0x2640) + 0x1000 + (x << 8), 0x100, r3v);
            target_020955c4(F(f.b, u32, 4) + 0x1100 + (x << 9), F(self, u32, 0x2640) + 0x1800 + (x << 8), 0x100, r3v);
        }
        break;
    }

    switch (F(h, u16, 0x50)) {
    case 0x10: target_02011960(self + 0xE158, 0, 0); left = 0; break;
    case 0x20: target_02011960(self + 0xE158, 0, 1); left = 1; break;
    case 0x30: target_02011960(self + 0xE158, 0, 2); left = 2; break;
    case 0x40: target_02011960(self + 0xE158, 0, 3); left = 3; break;
    case 0x80: target_02011960(self + 0xE158, 0, 4); left = 4; break;
    }
    target_01ff87cc(self + 0x263C, 0x28, target_0200aa84(self + 0xE220, 0, left) << 7);
    target_0200ea20(self + 0xE158, F(self, u32, 0x2648) >= 3 ? 1 : 0);
    target_01ff8364(f.b);
    target_01ff82f0(f.b, 2, 2);
    if (F(self, s16, 0x49CE) == 4 - (IS_ALT() ? 0 : 1)) {
        target_01ff81c4(f.c);
        target_01ff82f0(f.c, 8, 0xB0);
        target_01ff8488(f.c, 0, F(self, s32, 0x2520) + 4, 0, 0xB000);
        for (y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                v = target_01ff8a38(f.c, x << 2, (CELL(self) << 6) + (y << 2));
                target_01ff89bc(f.b, x, y, v);
            }
        }
        target_01ff81fc(f.c);
    } else {
        s32 cx = F(h, s16, 0x08);
        s32 cy = F(h, s32, 0x0C);
        for (y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                v = target_01ff8a38(self + 0x254C, x + (cx << 4), y + (cy << 4));
                target_01ff89bc(f.b, x, y, v);
            }
        }
    }
#define LOOP_B(X, Y)             for (y = 0; y < 0x10; y++) {                 for (x = 0; x < 0x10; x++) {                     u8 t = target_01ff8a38(f.b, X, Y); target_01ff89bc(self + 0x2574, x + 8, y + 8, t);                 }             }             break;
    switch (F(h, s32, 0x1C)) {
    case 0: LOOP_B(F(h, u8, 0x18) == 0 ? x : 0xF - x, y)
    case 1: LOOP_B(F(h, u8, 0x18) ? 0xF - y : y, 0xF - x)
    case 2: LOOP_B(F(h, u8, 0x18) ? x : 0xF - x, 0xF - y)
    case 3: LOOP_B(F(h, u8, 0x18) ? y : 0xF - y, x)
    }
    F(self, u8, 0x1DDEC) = 1;
    F(self, s32, 0x1DDF0) = arg;
    target_01ff81fc(f.a);
    target_01ff81fc(f.b);
}
