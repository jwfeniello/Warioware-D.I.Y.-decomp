typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct MemberFn {
    u32 a;
    u32 b;
};

extern "C" {
extern MemberFn target_020bfc00;
extern u8 target_0220b5e0[];
extern u8 *target_021cb850;
void target_02037bd4(u8 *o, u32 a1, int a2, int a3, int a4);
void target_02201864(u8 *o);
void target_021fd5b0(u8 *o, int a, int b, int c);
void target_0200ee2c(u8 *p, int v);
void target_0200f274(u8 *p, int v);
void target_02204444(u8 *o);
u32 target_022059e8(u8 *o);
void target_02203174(u8 *o, u32 p, int v);
void target_022030bc(u8 *o, u32 p, int v);
void target_02039864(u8 *o);
void target_02005ba4(u8 *p, int v);
void target_02005be0(u8 *p, int v);
void target_0202d610(u8 *p, int a, int b, int c);
int target_0202dde8(u8 *p);
int target_0202de40(u8 *p);
void target_022036c0(u8 *o);
void target_0220421c(u8 *o, MemberFn fn);
u32 target_0202d690(u8 *p, int a, int b);
int target_021e389c(u32 v, int a, int b);
int target_02203634(u8 *o);
void target_0200f084(u8 *p, int a, int b, int c, int d);
void target_0200ee5c(u8 *p, int a, MemberFn fn);
void target_021efec4(u8 *o);
void target_021fc764(u8 *o);
void target_02039d3c(u8 *o);
}

#define B(off) (*(u8 *)(o + (off)))
#define W(off) (*(s32 *)(o + (off)))
#define STATE W(0x2b730)
#define CLEAR_BIT0(off) (B(off) &= ~1)
#define SLOT_ENTRY(base) (target_021cb850 + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78)

extern "C" void ov019_021e74ec_usa_Function(u8 *o, u32 a1)
{
    target_02037bd4(o, a1, 0, 1, 0);

    s32 st = STATE;
    switch (st) {
    case 9:
    case 0x16:
    case 0x2d:
    case 0x33:
        if (B(0x2b82c) != 0) {
            target_02201864(o);
            return;
        }
        break;
    }

    switch (st) {
    case 0: {
        W(0x2b814) = -1;
        target_021fd5b0(o, 0, 0, 0);
        target_0200ee2c(o + 0x3d78, 1);
        B(0x58) |= 0x80;
        target_0200f274(o + 0x38, 8);
        s32 x = *(s32 *)(target_0220b5e0 + 0x758);
        s32 y = *(s32 *)(target_0220b5e0 + 0x75c) - 0x70;
        W(0xec) = x;
        W(0xf0) = y;
        break;
    }
    case 0xd:
    case 0x41: {
        B(0x58) |= 0x80;
        target_02204444(o);
        u32 p = target_022059e8(o);
        if (p != 0)
            target_02203174(o, p, 0);
        target_0200ee2c(o + 0x4618, 0);
        target_0200ee2c(o + 0x4788, 0);
        target_0200ee2c(o + 0x48f8, 0);
        target_0200ee2c(o + 0x4a68, 0);
        target_02039864(o);
        break;
    }
    case 0x1c:
    case 0x3f:
    case 0x44: {
        B(0x58) |= 0x80;
        u32 p = target_022059e8(o);
        if (p != 0)
            target_02203174(o, p, 1);
        break;
    }
    default: {
        B(0x58) |= 0x80;
        u32 p = target_022059e8(o);
        if (p != 0)
            target_022030bc(o, p, 1);
        break;
    }
    }

    if (STATE == 0)
        target_02005ba4(o + 0x29d8, 6);
    target_02005be0(o + 0x29e0, 0);

    st = STATE;
    u8 *rows = o + 0x2b7a0;
    s32 row = W(0x2b7ec) * 12;
    s32 col = W(0x2b7e8);
    switch (st) {
    case 5:
        target_0202d610(rows + row, 0, 4, 0);
        W(0x2b7ec)--;
        break;
    case 0xe:
        target_0202d610(o + 0x2b770 + col * 8, 0, 4, 0);
        W(0x2b7e8)--;
        break;
    case 0x1e:
        target_0202d610(rows + row, 0, 4, 0);
        W(0x2b7ec)--;
        break;
    case 0x42:
        target_0202d610(o + 0x2b848 + col, 0, 4, 0);
        W(0x2b7e8)--;
        break;
    }

    s32 limitA = target_0202dde8(SLOT_ENTRY());
    s32 limitB = target_0202de40(SLOT_ENTRY());

    st = STATE;
    if (st == 3 || st == 0xd) {
        target_022036c0(o);
        target_0200ee2c(o + 0x37b8, 0);
    } else if (st == 0xe) {
        u8 f0 = B(0x2b7f0);
        if ((f0 == 0 && B(0x2b7f1) == 0) || W(0x2b7e8) < limitA) {
            if (f0 != 0 || W(0x2b76c) == 0) {
                target_022036c0(o);
                target_0200ee2c(o + 0x37b8, 0);
            }
        }
    }

    switch (STATE) {
    case 3:
        target_0220421c(o, target_020bfc00);
        CLEAR_BIT0(0xf0bc);
        break;
    case 14:
        target_0220421c(o, target_020bfc00);
        if ((B(0x2b7f0) == 0 && B(0x2b7f1) == 0) || W(0x2b7e8) < limitA)
            CLEAR_BIT0(0xf0bc);
        break;
    case 30: {
        target_0220421c(o, target_020bfc00);
        u8 f0 = B(0x2b7f0);
        if ((f0 == 0 && B(0x2b7f1) == 0) || W(0x2b7ec) < limitB) {
            if (f0 == 0)
                CLEAR_BIT0(0xf0bc);
        }
        break;
    }
    case 5: case 15: case 16: case 18: case 23: case 25: case 27: case 31:
    case 56: case 57: case 60: case 62:
        target_0220421c(o, target_020bfc00);
        CLEAR_BIT0(0xef4c);
        break;
    case 32: case 41: case 48: case 49: case 53:
        target_0220421c(o, target_020bfc00);
        CLEAR_BIT0(0xeddc);
        break;
    case 6: case 7: case 8: case 9: case 11: case 17: case 19: case 20: case 21:
    case 22: case 24: case 26: case 33: case 34: case 35: case 36: case 37: case 38:
    case 39: case 40: case 42: case 43: case 44: case 45: case 47: case 50: case 51:
    case 52: case 54: case 55: case 58: case 67:
        target_0220421c(o, target_020bfc00);
        break;
    case 4: case 59: case 63: {
        target_0220421c(o, target_020bfc00);
        int r = target_021e389c(target_0202d690(rows + row, 0, 4), 0, 7);
        if (r == 1) {
            if (target_021e389c(target_0202d690(rows + row, 4, 4), 0, 5) == 1)
                CLEAR_BIT0(0xeddc);
        } else if (r == 3) {
            CLEAR_BIT0(0xef4c);
        }
        break;
    }
    }

    switch (STATE) {
    case 0xc:
    case 0x1c:
    case 0x3f:
    case 0x44:
        target_0200ee2c(o + 0x4058, 0);
        target_0200ee2c(o + 0x4338, 0);
        target_0200ee2c(o + 0x44a8, 0);
        break;
    }

    switch (STATE) {
    case 0xa: case 0x15: case 0x17: case 0x23: case 0x2e: case 0x30: case 0x35: case 0x42:
        target_0200f084(o + 0xd8d0, 0x100, target_02203634(o), 8, 4);
        target_0200ee5c(o + 0xd8d0, 0, target_020bfc00);
        break;
    case 0xd:
        target_021efec4(o);
        break;
    }

    switch (STATE) {
    case 0xc: case 0xd: case 0x1c: case 0x3f: case 0x41: case 0x44:
        target_021fc764(o);
        break;
    }

    target_0200ee2c(o + 0xc84, 0);
    target_02039d3c(o);
}
