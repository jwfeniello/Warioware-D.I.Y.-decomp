/* ov017 021e53e4: touch input handling per frame (hand written from retail disassembly). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
extern s32 target_021a2c88;
extern u8 target_020c97d8[];
extern u8 target_020c975c[];
extern u8 target_02202600[];

s32 target_021f5f7c(u8 *self);
s32 target_021f4ea4(u8 *self);
void target_021f1a80(u8 *self);
u16 *target_02005950(void *p, s32 idx);
s32 target_021f5cd8(u8 *self, s32 v);
s32 target_021f5d20(u8 *self, s32 v);
s32 target_021e5dbc(u8 *param, s32 idx);
s32 target_021f5d68(u8 *self, s32 v);
s32 target_021f5da8(u8 *self, s32 v);
void target_02013418(void *p, s32 a, s32 b, s32 c, s32 d, s32 e);
void target_02014d5c(void *p, s32 a, s32 b, s32 c, s32 d);
s32 target_01ff8a38(void *p, s32 a, s32 b);
void target_02005bbc(void *p, s32 v);
void target_02005ba4(void *p, s32 v);
s32 target_021f5de8(u8 *self);
void target_021f3434(u8 *self);
s32 target_021f50a8(u8 *self, s32 x, s32 y);
void target_0200ea20(void *p, s32 v);
s32 target_020b3f68(s32 a, s32 b);
void target_021e4664(void *p, s32 lo, s32 hi);
void target_021f1d0c(u8 *self);
void target_021f1dd4(u8 *self);
void target_021f34d0(u8 *self);
void target_02039d3c(u8 *self);

void ov017_021e53e4_usa_Function(u8 *self, u8 *param);
}

struct Vec { s32 v[2]; };
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; };
#define AT(T, off) (*(T *)(self + (off)))
#define PARAM_S16(off) (*(s16 *)(param + (off)))
#define G2(off) (*(s32 *)(target_02202600 + (off)))
#define STATE AT(s32, 0x1cd94)
#define MODE AT(s16, 0x2c62)
#define CURSOR_OBJ (self + 0x1ce40 + (target_021a2c88 << 8) + (AT(s32, 0x1dd40) << 7))
#define SOUND(off, id) target_02005bbc(self + (off), (id))

/* Converts the touch point to field coordinates and clamps the selection
   rectangle around the stored centre. */
#define SETUP_RECT()                                                          \
    do {                                                                      \
        s32 px = target_021f5cd8(self, PARAM_S16(0x54));                      \
        s32 py = target_021f5d20(self, PARAM_S16(0x56));                      \
        s32 h, w, sc, c;                                                      \
        AT(s32, 0x1dda0) = px;                                                \
        AT(s32, 0x1dda4) = py;                                                \
        sc = AT(s32, 0x1dd84);                                                \
        w = sc * AT(s32, 0x1dd5c);                                            \
        h = sc * AT(s32, 0x1dd60);                                            \
        if (w > AT(s32, 0x1dddc))                                             \
            w = AT(s32, 0x1dddc);                                             \
        if (h > AT(s32, 0x1dde0))                                             \
            h = AT(s32, 0x1dde0);                                             \
        w = target_020b3f68(w, sc);                                           \
        h = target_020b3f68(h, sc);                                           \
        c = AT(s32, 0x1dd64);                                                 \
        target_021e4664(self + 0x1dda0, c - w / 2, c + w / 2 - 1);            \
        c = AT(s32, 0x1dd68);                                                 \
        target_021e4664(self + 0x1dda4, c - h / 2, c + h / 2 - 1);            \
        AT(s32, 0x1dda8) = AT(s32, 0x1dda0);                                  \
        AT(s32, 0x1ddac) = AT(s32, 0x1dda4);                                  \
    } while (0)

void ov017_021e53e4_usa_Function(u8 *self, u8 *param) {
    s32 x, y, prev, idx, mode;

    if (target_021f5f7c(self) != 0)
        return;
    if (AT(u8, 0x1cda0) == 0)
        return;
    if (target_021f4ea4(self) != 0)
        return;

    if (AT(u8, 0x1cda3) == 0)
        AT(u8, 0x1cda3) = 1;

    if (AT(u8, 0x1cdcf) != 0 && AT(u8, 0x1cd9c) == 0) {
        switch (MODE) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            AT(Bits, 0x90c4).b0 = 1;
            break;
        }
    }

    mode = MODE;
    idx = param[0x1e];
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
        if (!AT(Bits, 0x1b990).b7)
            target_021f1a80(self);
        break;
    }

    {
        s32 py = PARAM_S16(0x10);
        x = target_021f5cd8(self, (s16)(*target_02005950(target_020c97d8, idx) - py));
    }
    y = target_021f5d20(self, target_021e5dbc(param, idx));

    switch (MODE) {
    case 9:
        if (AT(s16, 0x5df6) == 4)
            break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7: {
        u32 keys = target_020c975c[0x78] ? *(u32 *)target_020c975c : 0;
        if (keys & 0x300) {
            x = target_021f5d68(self, (x + 4) & ~7);
            y = target_021f5da8(self, (y + 4) & ~7);
        }
        break;
    }
    }

    mode = MODE;
    prev = STATE;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (prev != 1) {
            target_02013418(CURSOR_OBJ, x, y, x, y, 0);
            SOUND(0x2b74, (s16)(MODE + 0xb0));
            STATE = 1;
        }
        break;
    case 9:
        if (prev != 0x12 && prev != 0x13) {
            switch (AT(s16, 0x5df6)) {
            case 0:
                AT(u32, 0x1de48) = 0x21ffa28;
                break;
            case 1:
                AT(u32, 0x1de48) = 0x21ffb28;
                break;
            case 2:
                AT(u32, 0x1de48) = 0x21ffc28;
                break;
            }
            switch (AT(s16, 0x5df6)) {
            case 4: {
                s32 hit = target_01ff8a38(CURSOR_OBJ, x, y);
                if (hit != target_021f5de8(self)) {
                    s32 v;
                    Vec p;
                    AT(u8, 0x1cda1) = 1;
                    v = target_021f5de8(self);
                    target_02014d5c(CURSOR_OBJ, x, y, v, 0);
                    p.v[0] = G2(0x2a8);
                    p.v[1] = G2(0x2ac) - 0x70;
                    AT(Vec, 0x94) = p;
                    SOUND(0x2b6c, 0xa1);
                } else {
                    target_021f3434(self);
                    target_02005ba4(self + 0x2b64, 5);
                }
                break;
            }
            case 3:
                AT(s32, 0x1dda8) = x;
                AT(s32, 0x1ddac) = y;
                AT(u32, 0x1de48) = 0x21ffd28;
                STATE = 0x13;
                SOUND(0x2b6c, 0xb6);
                break;
            default: {
                s32 v = target_021f5de8(self);
                target_02013418(CURSOR_OBJ, x, y, x, y, v);
                SOUND(0x2b74, 0xa0);
                STATE = 0x12;
                break;
            }
            }
        }
        break;
    case 4:
        if (target_021f50a8(self, x, y) != 0) {
            AT(u8, 0x1cda1) = 1;
            target_02014d5c(CURSOR_OBJ, x, y, 0, 0);
            Vec p;
            p.v[0] = G2(0x2a0);
            p.v[1] = G2(0x2a4) - 0x70;
            AT(Vec, 0x94) = p;
            SOUND(0x2b6c, 0xa1);
        } else {
            target_021f3434(self);
            target_02005ba4(self + 0x2b64, 5);
        }
        break;
    case 6:
        AT(s32, 0x1dda8) = x;
        AT(s32, 0x1ddac) = y;
        STATE = 2;
        SOUND(0x2b6c, 0x9e);
        target_0200ea20(self + 0xe158, 0);
        break;
    case 7:
        AT(s32, 0x1dda8) = x;
        AT(s32, 0x1ddac) = y;
        STATE = 0x11;
        SOUND(0x2b6c, 0x9e);
        break;
    case 3:
        AT(s32, 0x1dda8) = x;
        AT(s32, 0x1ddac) = y;
        if (STATE != 3) {
            AT(u32, 0x1de48) = 0x21ffd28;
            STATE = 3;
            SOUND(0x2b6c, 0xb6);
        }
        break;
    case 5: {
        switch (AT(s16, 0x3bd2)) {
        case 0: STATE = 8; break;
        case 1: STATE = 9; break;
        case 2: STATE = 10; break;
        case 3: STATE = 11; break;
        case 4: STATE = 12; break;
        case 5: STATE = 13; break;
        case 6: STATE = 14; break;
        case 7: STATE = 15; break;
        case 8: STATE = 16; break;
        }
        break;
    }
    }

    {
        s32 cur = STATE;
        if (cur != prev) {
            switch (cur) {
            case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
                SETUP_RECT();
                SOUND(0x2b6c, 0x2f);
                break;
            }
        }
    }

    if (MODE == 8) {
        switch (STATE) {
        case 4:
            break;
        case 5: {
            s32 lo = AT(s32, 0x1dda0), ylo = AT(s32, 0x1dda4);
            s32 hi = AT(s32, 0x1dda8), yhi = AT(s32, 0x1ddac);
            if (lo > hi) {
                s32 t = lo;
                lo = hi;
                hi = t;
            }
            if (ylo > yhi) {
                s32 t = ylo;
                ylo = yhi;
                yhi = t;
            }
            if (x >= lo && x <= hi && y >= ylo && y <= yhi) {
                AT(s32, 0x1ddc4) = target_021f5cd8(self, PARAM_S16(0x54));
                AT(s32, 0x1ddc8) = target_021f5d20(self, PARAM_S16(0x56));
                STATE = 6;
                target_021f1d0c(self);
                AT(u8, 0x1cd9e) = 1;
                SOUND(0x2b6c, 0x32);
            } else {
                u8 *obj;
                target_021f1dd4(self);
                obj = self + 0x8f28 + (AT(u8, 0x1cd9c) ? 3 : 1) * 0x170;
                ((Bits *)(obj + 0x2c))->b0 = 1;
            }
            break;
        }
        case 6:
            break;
        default:
            SETUP_RECT();
            target_021f34d0(self);
            STATE = 4;
            AT(u8, 0x1cdab) = 0;
            SOUND(0x2b6c, 0x2f);
            break;
        }
    }

    target_02039d3c(self);
}
