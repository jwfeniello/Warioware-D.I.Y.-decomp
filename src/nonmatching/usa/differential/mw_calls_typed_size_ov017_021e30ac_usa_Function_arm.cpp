/* WarioWare D.I.Y., ARM946E-S. ov017 021e30ac: per-frame update of a scrollable canvas view. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;

extern "C" void target_021f1524(...);
extern "C" s32 target_0200aa84(...);
extern "C" void target_01ff87fc(...);
extern "C" u64 target_020b4174(s32, s32);
extern "C" s32 target_020b3f68(s32, s32);
extern "C" void target_021e675c(...);
extern "C" void target_021e69cc(...);
extern "C" void target_02011960(...);
extern "C" void target_02005bbc(...);
extern "C" void target_02005be0(...);
extern "C" void target_021f180c(...);
extern "C" void target_021f2d0c(...);
extern "C" void target_021e4680(...);
extern "C" void target_021f3ae8(...);
extern "C" void target_021f2b74(...);
extern "C" void target_021f3a64(...);
extern "C" void target_02012f54(...);
extern "C" s32 target_021f5de8(...);
extern "C" void target_02012c1c(...);
extern "C" void target_0201308c(...);
extern "C" void target_021e4664(...);
extern "C" void target_021f6358(...);
extern "C" void target_02013820(...);
extern "C" void target_0201351c(...);
extern "C" void target_02013c70(...);
extern "C" s32 target_02031458(...);
extern "C" void target_020168f8(...);
extern "C" u16 *target_02005950(...);
extern "C" void target_02039198(...);
extern "C" void target_020378f8(...);
extern "C" void target_021f15a0(...);
extern "C" s32 target_02039d1c(...);
extern "C" void target_02039d4c(...);

extern "C" u8 target_020c975c[];
extern "C" u8 target_021cad24[];
extern "C" u8 target_020c97d8[];
extern "C" u8 target_020c94f4[];
extern "C" u16 target_021ff8d4[];
extern "C" s32 target_021a2c94;
extern "C" s32 target_021a2bcc;
extern "C" s32 target_021a2c88;
extern "C" s32 target_021a2c8c;
extern "C" s32 target_021cb850;

#define P ((u8 *)self)
#define W(o) (*(s32 *)(P + (o)))
#define UW(o) (*(u32 *)(P + (o)))
#define B(o) (*(u8 *)(P + (o)))
#define H(o) (*(u16 *)(P + (o)))
#define BIT3(o) ((B(o) >> 3) & 1)
#define BIT7(o) ((B(o) >> 7) & 1)
#define VFN(obj, off) (*(s32 (**)(void *))(*(u8 **)(obj) + (off)))
#define VBASE_1C() (*(s32 *)(P + *(s32 *)(*(u8 **)P - 0xc) + 0x1c))
#define GIDX target_021a2c88
#define LAYER(g) (P + 0x1d240 + ((g) << 7))
#define SRC_LAYER(g) (P + 0x1ce40 + ((g) << 8) + (W(0x1dd40) << 7))
#define DST_BUF() (*(u8 **)(P + (GIDX << 7) + 0x1d244))
#define DST_LEN() (*(u32 *)(P + (GIDX << 7) + 0x1d248))

#define LOAD_TILES(page, bank)                                            \
    do {                                                                  \
        s32 _a = (page) << 10;                                            \
        s32 _b = (bank) << 7;                                             \
        target_01ff87fc(P + 0x25ec, 0x18, _a, _b, 0x400);                 \
        target_01ff87fc(P + 0x25ec, 0x18, _a, _b + 0x400, 0x400);         \
        target_01ff87fc(P + 0x25ec, 0x28, _a, _b, 0x400);                 \
        target_01ff87fc(P + 0x25ec, 0x28, _a, _b + 0x400, 0x400);         \
    } while (0)

#define COPY_HI(srcp)                                                     \
    do {                                                                  \
        u8 *_s = (srcp);                                                  \
        u8 *_d = DST_BUF();                                               \
        if (_s != 0 && _d != 0) {                                         \
            u32 _i;                                                       \
            for (_i = 0; _i < (r3v = DST_LEN()); _i++) {                  \
                *_d = (u8)((*_d & 0xf) | (*_s << 4));                     \
                _s++;                                                     \
                _d++;                                                     \
            }                                                             \
        }                                                                 \
    } while (0)

#define IS_SCROLL_STATE(s) ((u32)((s) - 4) <= 12 && (s) != 5 && (s) != 7)

#define SLIDER(field, slot, lo, hi, btn_lo, btn_hi)                         \
    do {                                                                    \
        u8 *_r = *(u8 **)(target_021cad24 + 0xb2c) + 0xb104 + target_021a2bcc * 0x88; \
        r3v = (u32)(s32)*(s8 *)(_r + (slot));                               \
        L.v = (s8)(W(field) + *(s8 *)(_r + (slot)));                          \
        target_021e4680(&L.v, (lo), (hi));                                    \
        *(s8 *)(_r + (slot)) = L.v;                                           \
        target_021f3ae8(self, 0);                                           \
        if (L.v == (lo))                                                      \
            target_02011960(P + (btn_lo), 0, 2);                            \
        if (L.v == (hi))                                                      \
            target_02011960(P + (btn_hi), 0, 2);                            \
        if (L.v == (lo) || L.v == (hi))                                         \
            target_02005be0(P + 0x2b84, 0);                                 \
    } while (0)

extern "C" void ov017_021e30ac_usa_Function(void *self, s32 a1, s32 a2, u32 a3)
{
    /* r3v mirrors the retail r3 leftover: 02039d4c reads r3 on one path. */
    u32 r3v = a3;
    s32 dx, dy;
    s32 up, down, right, left;
    s32 state;
    struct { s32 pad0; s8 v2; s8 v; s16 pad; s32 frame; } L;

    if (B(0x1ddec) != 0) {
        B(0x1ddec) = 0;
        target_021f1524(self, W(0x1ddf0));
    }
    {
        u8 *obj = P + 0x38;
        (*(void (**)(void *, s32))(*(u8 **)obj + 0xc))(obj, VBASE_1C());
    }
    W(0x1cdc8)++;

    if (BIT3(0x14a38)) {
        s32 bank = target_0200aa84(P + 0xf420);
        s32 page = (UW(0x44) >> 14) & 0xf;
        if (page != W(0x1cdd0)) {
            W(0x1cdd0) = page;
            LOAD_TILES(page, bank);
        }
        return;
    }

    dx = 0;
    dy = 0;
    if (W(0x1bef4) == 0) {
        u32 keys = target_020c975c[0x78] != 0 ? *(u32 *)target_020c975c : 0;
        s32 ystill, xstill;
        s32 a, b, c, d;
        s32 oldx, oldy;

        if (!BIT7(0x58) && !BIT7(0x8e70)) {
            if ((keys & 0x40) || (keys & 0x400))
                dy--;
            if ((keys & 0x80) || (keys & 2))
                dy++;
            if ((keys & 0x10) || (keys & 1))
                dx++;
            if ((keys & 0x20) || (keys & 0x800))
                dx--;
        }
        ystill = dy == 0;
        up = ystill && W(0x1dd80) == -1;
        down = ystill && W(0x1dd80) == 1;
        xstill = dx == 0;
        right = xstill && W(0x1dd7c) == 1;
        left = xstill && W(0x1dd7c) == -1;

        state = W(0x1cd94);
        if (IS_SCROLL_STATE(state)) {
            if (W(0x1dd7c) != 0 || W(0x1dd80) != 0) {
                if ((s32)(target_020b4174(W(0x1cdc8), W(0x1dd84) / 2) >> 32) == 0) {
                    if (W(0x1dd64) != W(0x1dd4c)) {
                        W(0x1dd7c) = 0;
                        W(0x1dd4c) = W(0x1dd64);
                    }
                    if (W(0x1dd68) != W(0x1dd50)) {
                        W(0x1dd80) = 0;
                        W(0x1dd50) = W(0x1dd68);
                    }
                    if (dx == 0)
                        dx += W(0x1dd7c);
                    if (dy == 0)
                        dy += W(0x1dd80);
                }
            }
        } else {
            W(0x1dd7c) = 0;
            W(0x1dd80) = 0;
        }

        if (!BIT7(0x58) && !BIT7(0x8e70)) {
            if (!BIT3(0xb788) && dy < 0)
                dy = 0;
            if (!BIT3(0xb8f8) && dy > 0)
                dy = 0;
            if (!BIT3(0xbbd8) && dx > 0)
                dx = 0;
            if (!BIT3(0xba68) && dx < 0)
                dx = 0;
        }
        if (dx != 0 || dy != 0) {
            u8 *obj = P + 0x1b970;
            if (VFN(obj, 0x2c)(obj) != 0)
                target_021e675c(self, obj);
            target_021e69cc(self, obj);
        }
        target_02011960(P + 0xb768, 0, 0);
        target_02011960(P + 0xb8d8, 0, 0);
        target_02011960(P + 0xbbb8, 0, 0);
        target_02011960(P + 0xba48, 0, 0);
        dx += W(0x1dd74);
        dy += W(0x1dd78);
        if (dy < 0 || up)
            target_02011960(P + 0xb768, 0, 1);
        if (dy > 0 || down)
            target_02011960(P + 0xb8d8, 0, 1);
        if (dx > 0 || right)
            target_02011960(P + 0xbbb8, 0, 1);
        if (dx < 0 || left)
            target_02011960(P + 0xba48, 0, 1);
        if (W(0x1dd7c) != 0 || W(0x1dd80) != 0 || dx != 0 || dy != 0)
            target_02005bbc(P + 0x2b7c, 0xa7);

        oldx = W(0x1dd64);
        oldy = W(0x1dd68);
        W(0x1dd4c) += dx;
        W(0x1dd50) += dy;
        a = BIT3(0xb788) ? 1 : 0;
        b = BIT3(0xb8f8) ? 1 : 0;
        c = BIT3(0xbbd8) ? 1 : 0;
        d = BIT3(0xba68) ? 1 : 0;
        target_021f180c(self);
        if (a != (BIT3(0xb788) ? 1 : 0) || b != (BIT3(0xb8f8) ? 1 : 0) ||
            c != (BIT3(0xbbd8) ? 1 : 0) || d != (BIT3(0xba68) ? 1 : 0))
            target_021f2d0c(self);
        if (oldx == W(0x1dd64) && oldy == W(0x1dd68))
            target_02005be0(P + 0x2b7c, 0);

        if (target_021a2c94 == 1) {
            if (W(0x1dde4) != 0) {
                SLIDER(0x1dde4, 0x85, -0x60, 0x60, 0xd500, 0xd670);
            }
            r3v = (u32)(P + 0x1d000);
            if (W(0x1dde8) != 0) {
                u8 *_r = *(u8 **)(target_021cad24 + 0xb2c) + 0xb104 + target_021a2bcc * 0x88;
                L.v2 = (s8)(W(0x1dde8) + *(s8 *)(_r + 0x86));
                r3v = W(0x1dde8) + *(s8 *)(_r + 0x86);
                *(s8 *)(_r + 0x86) = (s8)r3v;
                target_021e4680(&L.v2, -0x40, 0x40);
                *(s8 *)(_r + 0x86) = L.v2;
                target_021f3ae8(self, 0);
                if (L.v2 == -0x40)
                    target_02011960(P + 0xd220, 0, 2);
                if (L.v2 == 0x40)
                    target_02011960(P + 0xd390, 0, 2);
                if (L.v2 == -0x40 || L.v2 == 0x40)
                    target_02005be0(P + 0x2b84, 0);
            }
            if (W(0x1dde4) != 0 || W(0x1dde8) != 0)
                target_021f2b74(self);
            target_021f3a64(self);
        }

        state = W(0x1cd94);
        if (state == 3) {
            u8 *obj = P + 0x1b970;
            if (VFN(obj, 0x2c)(obj) != 0) {
                target_02005bbc(P + 0x2b6c, 0xb6);
                target_02012f54(SRC_LAYER(GIDX), W(0x1dda8), W(0x1ddac), 0);
                r3v = 0;
            } else {
                target_02005be0(P + 0x2b6c, 0);
            }
        } else if (state == 0x13) {
            u8 *obj = P + 0x1b970;
            if (VFN(obj, 0x2c)(obj) != 0) {
                s32 t;
                target_02005bbc(P + 0x2b6c, 0xb6);
                t = target_021f5de8(self);
                target_02012f54(SRC_LAYER(GIDX), W(0x1dda8), W(0x1ddac), t);
                r3v = t;
            } else {
                target_02005be0(P + 0x2b6c, 0);
            }
        }
    }

    state = W(0x1cd94);
    if (state == 5 || state == 6) {
        if (B(0x1cd9e) != 0 || target_021a2c94 == 1 || B(0x23e55) != 0) {
            s32 my, mx;
            B(0x1cd9e) = 0;
            target_02012c1c(LAYER(GIDX), SRC_LAYER(GIDX));
            my = W(0x1dda4);
            if (my > W(0x1ddac))
                my = W(0x1ddac);
            mx = W(0x1dda0);
            if (mx > W(0x1dda8))
                mx = W(0x1dda8);
            target_0201308c(LAYER(GIDX), W(0x1ddcc) + mx + (H(0x1de50) >> 1),
                            W(0x1ddd0) + my + (H(0x1de52) >> 1), W(0x1ddd0) + my);
            r3v = W(0x1ddd0) + my;
        }
    } else {
        target_02012c1c(LAYER(GIDX), SRC_LAYER(GIDX));
        r3v = (u32)(P + 0x1ce40);
    }

    state = W(0x1cd94);
    if (IS_SCROLL_STATE(state)) {
        s32 zoom = W(0x1dd84);
        s32 w = zoom * W(0x1dd5c);
        s32 h = zoom * W(0x1dd60);
        s32 vw, vh;
        if (w > W(0x1dddc))
            w = W(0x1dddc);
        if (h > W(0x1dde0))
            h = W(0x1dde0);
        vw = target_020b3f68(w, zoom);
        vh = target_020b3f68(h, zoom);
        if (state == 6) {
            W(0x1ddcc) += dx;
            W(0x1ddd0) += dy;
            if (dx != 0 || dy != 0) {
                s32 my, mx;
                target_02012c1c(LAYER(GIDX), SRC_LAYER(GIDX));
                my = W(0x1dda4);
                if (my > W(0x1ddac))
                    my = W(0x1ddac);
                mx = W(0x1dda0);
                if (mx > W(0x1dda8))
                    mx = W(0x1dda8);
                target_0201308c(LAYER(GIDX), W(0x1ddcc) + mx + (H(0x1de50) >> 1),
                                W(0x1ddd0) + my + (H(0x1de52) >> 1), H(0x1de52));
                r3v = H(0x1de52);
            }
        } else {
            s32 cx, cy;
            W(0x1dda8) += dx;
            W(0x1ddac) += dy;
            cx = W(0x1dd64);
            target_021e4664(P + 0x1dda8, cx - vw / 2, cx + vw / 2 - 1);
            cy = W(0x1dd68);
            target_021e4664(P + 0x1ddac, cy - vh / 2, cy + vh / 2 - 1);
            r3v = cy + vh / 2;
        }
    }

    target_021f6358(self);
    L.frame = W(0x1cdc8);
    switch (W(0x1cd94)) {
    case 2: {
        u32 hh, hw;
        s32 x, y;
        target_0201308c(LAYER(GIDX), W(0x1dda8), W(0x1ddac), GIDX);
        hh = H(0x1de52) >> 1;
        hw = H(0x1de50) >> 1;
        y = W(0x1ddac);
        x = W(0x1dda8);
        target_02013820(LAYER(GIDX), x - hw - 1, y - hh - 1, x + hw, y + hh, 1, 0xc, &L.frame);
        r3v = x + hw;
        break;
    }
    case 0x11: {
        u32 hs;
        s32 x, y;
        target_0201308c(LAYER(GIDX), W(0x1dda8), W(0x1ddac), GIDX);
        hs = target_021ff8d4[W(0x1de38)] >> 1;
        y = W(0x1ddac);
        x = W(0x1dda8);
        target_02013820(LAYER(GIDX), x - hs - 1, y - hs - 1, x + hs, y + hs, 1, 0xc, &L.frame);
        r3v = x + hs;
        break;
    }
    case 8:
    case 9:
    case 10:
        target_0201351c(LAYER(GIDX), W(0x1dda0), W(0x1dda4), W(0x1dda8), W(0x1ddac), 1, 0xc, &L.frame);
        r3v = W(0x1dda8);
        break;
    case 5:
    case 6: {
        s32 oy = W(0x1ddd0);
        s32 ox = W(0x1ddcc);
        target_02013820(LAYER(GIDX), W(0x1dda0) + ox, W(0x1dda4) + oy, W(0x1dda8) + ox,
                        W(0x1ddac) + oy, 5, 0xe, &L.frame);
        r3v = W(0x1dda8) + ox;
        break;
    }
    case 4:
    case 11:
    case 12:
    case 13:
        target_02013820(LAYER(GIDX), W(0x1dda0), W(0x1dda4), W(0x1dda8), W(0x1ddac), 1, 0xc, &L.frame);
        r3v = W(0x1dda8);
        break;
    case 14:
    case 15:
    case 16:
        target_02013c70(LAYER(GIDX), W(0x1dda0), W(0x1dda4), W(0x1dda8), W(0x1ddac), 1, 0xc, &L.frame);
        r3v = W(0x1dda8);
        break;
    }

    if (B(0x23e54) == 0) {
        s32 m, n, lim;
        target_02012c1c(P + 0x1d440 + (GIDX << 7), LAYER(GIDX));
        m = W(0x1dde0);
        if (m < W(0x1dddc))
            m = W(0x1dddc);
        n = W(0x1dd60);
        if (n < W(0x1dd5c))
            n = W(0x1dd5c);
        r3v = m;
        lim = target_020b3f68(m << 12, n);
        if (W(0x1dd98) > lim) {
            if (B(0x1cd9c) == 0 || B(0x1cd9d) != 0 || B(0x1cda7) == 0) {
                s32 scale, ry, rx, cy, cx;
                L.frame = (u32)W(0x1cdc8) >> 1;
                scale = W(0x1dd98);
                ry = target_020b3f68((W(0x1dde0) / 2) << 12, scale);
                cy = W(0x1dd68);
                rx = target_020b3f68((W(0x1dddc) / 2) << 12, scale);
                cx = W(0x1dd64);
                target_02013820(P + 0x1d440 + (GIDX << 7), cx - rx, cy - ry, cx + rx - 1, cy + ry - 1, 5,
                                3, &L.frame);
                r3v = cx + rx - 1;
            }
        }
    }

    {
        u8 busy = B(0x1cd9c);
        if (busy == 0 && B(0x23e55) != 0) {
            COPY_HI(*(u8 **)(P + 0x1d944));
        } else if (busy != 0 && B(0x23e56) != 0) {
            COPY_HI(*(u8 **)(P + 0x1d944));
        } else if (B(0x1cdaa) != 0 && busy == 0 && target_021a2c94 == 1 &&
                   target_02031458(target_021cb850, target_021a2bcc, target_021a2c8c) >= 2) {
            s32 prev = GIDX - 1;
            if (prev < 0)
                prev = target_02031458(target_021cb850, target_021a2bcc, target_021a2c8c) - 1;
            COPY_HI(*(u8 **)(P + (prev << 8) + (W(0x1dd40) << 7) + 0x1ce44));
        } else if (B(0x1cda9) != 0 && B(0x1cd9c) == 0) {
            u8 *_s = *(u8 **)(P + 0x1d8c4);
            u8 *_d = DST_BUF();
            if (_s != 0 && _d != 0) {
                u32 _i;
                for (_i = 0; _i < (r3v = DST_LEN()); _i++) {
                    *_d = (u8)((*_d & 0xf) | (*_s & 0xf0));
                    _s++;
                    _d++;
                }
            }
        }
    }

    target_020168f8(P + 0x1cdd4 + GIDX * 0xc);
    target_020168f8(P + 0x1ce04 + GIDX * 0xc);
    {
        u16 a0 = *target_02005950(target_020c97d8, 0xc);
        if (*target_02005950(target_020c97d8, 0) == a0) {
            u16 a1 = target_02005950(target_020c97d8, 0xc)[1];
            if (target_02005950(target_020c97d8, 0)[1] == a1)
                target_02005be0(P + 0x2b74, 0);
        }
    }
    {
        u8 *obj = P + 0x1b970;
        if (VFN(obj, 0x2c)(obj) == 0)
            target_02005be0(P + 0x2b74, 0);
    }
    target_02039198(self);
    target_020378f8(self, 0x20, VBASE_1C());
    target_021f15a0(self);

    if (B(0x1cda5) == 0) {
        *(s32 *)(target_020c94f4 + 0x68) = 0;
        *(s32 *)(target_020c94f4 + 0xbc) = 0;
        *(s32 *)(target_020c94f4 + 0xc0) = 0;
    } else {
        *(s32 *)(target_020c94f4 + 0x68) = 2;
        *(s32 *)(target_020c94f4 + 0xbc) = W(0x1dd64) * W(0x1dd84) - W(0x1dd44);
        *(s32 *)(target_020c94f4 + 0xc0) = W(0x1dd68) * W(0x1dd84) - W(0x1dd48);
        r3v = W(0x1dd68);
    }

    if (B(0x1cd9c) != 0 || target_021a2c94 == 1 || target_021a2c94 == 4) {
        s32 page = (UW(0x44) >> 14) & 0xf;
        if (page != W(0x1cdd0)) {
            s32 bank;
            W(0x1cdd0) = page;
            bank = target_0200aa84(P + 0xf420);
            LOAD_TILES(page, bank);
            r3v = (bank << 7) + 0x400;
        }
    }

    switch (target_021a2c94) {
    case 0:
    case 1:
    case 3:
    case 4:
        if (target_02039d1c(self) != 0) {
            u8 *base = *(u8 **)(target_021cad24 + 0xb2c);
            u32 n = *(u32 *)(base + 0xea6c);
            r3v = (u32)base;
            if (n < 0x9e340)
                *(u32 *)(base + 0xea6c) = n + 1;
        }
        break;
    }
    target_02039d4c(self, (target_021a2c94 == 2 || target_021a2c94 == 5) ? 2 : 0, 0, r3v);
}
