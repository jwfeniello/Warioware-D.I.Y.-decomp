typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
int target_0201168c(u8 *a, int b);
void target_02037d88(u8 *a, int b, int c, int d, int e, int f);
void target_02011960(u8 *a, int b, int c);
void target_02005ba4(u8 *a, int b);
void target_021ef78c(u8 *o);
void target_021ef840(u8 *o);
void target_021ef9c8(u8 *o);
void target_021efaf0(u8 *o);
void target_021efb6c(u8 *o);
void target_021ef75c(u8 *o);
int target_02039dbc(void);
void target_02005f8c(u8 *a, int b);
void target_02005f30(u8 *a, int b);
int target_0200c3cc(u8 *a, int b);
void target_02039534(u8 *o, int v);
void target_02037cb4(u8 *o, int a, int b);
void target_02037c4c(u8 *o, int a, int b);
void target_021f1dd4(u8 *o);
void target_021f4ea4(u8 *o);
void target_0200136c(u8 *a);
void target_021f293c(u8 *o, u8 *p);
void target_021f42e8(u8 *o);
void target_021f429c(u8 *o);
void target_021f2358(u8 *o);
void target_021f266c(u8 *o);
void target_01ff8364(u8 *a);
void target_01ff863c(u8 *a, u32 b, int c, int d);
void target_02011cc8(u8 *a, int b);
void target_0200aa2c(u8 *a, int b);
void target_0200ee2c(u8 *a, int b);
void target_021f0180(u8 *o, int b);
void target_021f0d50(u8 *o, int b);
void target_021f12a8(u8 *o);
void target_021efc38(u8 *o, int b);
void target_02039d3c(u8 *o);

extern u8 target_022007e8[];
extern u8 target_020ca010[];
extern s32 target_021a2c94;
extern u8 target_021a2760[];
extern u8 target_022052c4[];
extern u8 target_021ffa28[];
extern u8 target_021ffb28[];
extern u8 target_021ffc28[];
extern u8 target_021ffd28[];
extern u8 target_022054dc[];
extern u8 target_022054ec[];
extern u8 target_02202c6c[];
}

#define O8(off) (*(u8 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define O32(off) (*(s32 *)(o + (off)))
#define MODE S16(0x2c62)
#pragma always_inline on
static inline int IsG(void)
{
    return target_021a2c94 == 2 || target_021a2c94 == 5;
}
#pragma always_inline off
#define IS_G IsG()
#define LAYOUT(a, b) ((s16)(O32(a) == O32(b) ? S16(b - 4) : -1))

extern "C" void ov017_021e6d18_usa_Function(u8 *o)
{
    int r4, sel, m;
    u8 *e;

    r4 = target_0201168c(o + 0x2b8c, MODE);
    e = target_022007e8 + (MODE << 6);
    target_02037d88(o + 0x1c660, *(s16 *)(e + 8), *(s16 *)(e + 2), (s16)(*(s16 *)(e + 4) + 0xc0), 0xf, 0xac);
    target_02011960(o + 0x9208, 0, 0);
    target_02005ba4(o + 0x2b64, 5);

    switch (MODE) {
    case 8:
        target_021efaf0(o);
        r4 = target_0201168c(o + 0x5950, S16(0x5a26));
        break;
    case 5:
        target_021ef78c(o);
        r4 = target_0201168c(o + 0x3afc, S16(0x3bd2));
        break;
    case 6:
        target_021ef840(o);
        r4 = target_0201168c(o + 0x48f8, S16(0x49ce));
        break;
    case 7:
        target_021ef9c8(o);
        r4 = target_0201168c(o + 0x5124, S16(0x51fa));
        break;
    case 9:
        target_021efb6c(o);
        r4 = target_0201168c(o + 0x5d20, S16(0x5df6));
        break;
    default:
        target_021ef75c(o);
        break;
    }

    m = MODE;
    if (((s16)m == 5 || (s16)m == 6 || (s16)m == 7) && target_02039dbc() && O8(0x1cd9c) == 0) {
        target_02005f8c(target_020ca010, 0x10);
        if (O8(0x1cdc4) == 0)
            target_02005f30(target_020ca010, 0x165);
        else
            target_02005f30(target_020ca010, 0x14b);
    }

    m = MODE;
    sel = 0;
    switch (m) {
    case 4:
        if (IS_G)
            sel = 1;
        break;
    case 9: {
        if (O8(0x1cd9c) == 0 && IS_G && S16(0x5df6) == 4)
            sel = 1;
        if (O8(0x1cd9c) != 0 && IS_G && S16(0x5df6) == 4)
            sel = 2;
        break;
    }
    }

    if (m == 6) {
        if (IS_G)
            target_02039534(o, target_0200c3cc(target_021a2760, S16(0x49ce) + 0xf0089));
        else
            target_02039534(o, target_0200c3cc(target_021a2760, S16(0x49ce) + 0xf0074));
    } else if (O32(0x1cd94) != 5) {
        target_02037cb4(o, r4, sel);
    } else {
        target_02037c4c(o, r4, sel);
    }

    target_021f1dd4(o);
    target_021f1dd4(o);
    target_021f4ea4(o);
    O32(0x1cd94) = 0;
    target_0200136c(target_022052c4);

    switch (MODE) {
    case 0:
        *(u8 **)(o + 0x1de48) = target_021ffa28;
        break;
    case 1:
        *(u8 **)(o + 0x1de48) = target_021ffb28;
        break;
    case 2:
        *(u8 **)(o + 0x1de48) = target_021ffc28;
        break;
    case 3:
        *(u8 **)(o + 0x1de48) = target_021ffd28;
        break;
    case 5:
        switch (S16(0x3bd2)) {
        case 0: case 3: case 6:
            *(u8 **)(o + 0x1de48) = target_021ffa28;
            break;
        case 1: case 4: case 7:
            *(u8 **)(o + 0x1de48) = target_021ffb28;
            break;
        case 2:
            *(u8 **)(o + 0x1de48) = target_021ffc28;
            break;
        }
        break;
    case 6:
        *(u8 **)(o + 0x1de48) = 0;
        target_021f293c(o, target_022054dc);
        target_021f42e8(o);
        target_021f2358(o);
        target_01ff8364(o + 0x2614);
        {
            int k = S16(0x49ce);
            target_01ff863c(o + 0x2614, ((u32 *)(target_02202c6c + IS_G * 0x14))[k], 0, 1);
        }
        target_02011cc8(o + 0x7bfc, LAYOUT(0x1de10, 0x1de0c));
        target_0200aa2c(o + 0xae20, 0xf1);
        target_0200ee2c(o + 0xde78, 0);
        break;
    case 7:
        target_021f293c(o, target_022054ec);
        target_021f429c(o);
        target_021f266c(o);
        target_02011cc8(o + 0x7bfc, LAYOUT(0x1de28, 0x1de24));
        target_0200aa2c(o + 0xae20, 0xf2);
        target_0200ee2c(o + 0xde78, 0);
        break;
    }

    switch (MODE) {
    case 6:
        target_021f0180(o, 0x38);
        break;
    case 7:
        target_021f0d50(o, 0x38);
        break;
    case 9:
        target_021f12a8(o);
        break;
    default:
        target_021efc38(o, 0x38);
        break;
    }

    m = MODE;
    switch (m) {
    case 0: case 1: case 2: case 3: case 4: case 8: case 9:
        *(u16 *)(o + 0x1cd98) = (u16)m;
        break;
    }
    target_02039d3c(o);
}
