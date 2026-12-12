/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTouchYRelative_021e5dbc target_021e5dbc
#define _s32_div_f target_020b3f68
#define ClampInt_021e4664 target_021e4664
#define GetTouchHistoryEntry target_02005950
#define GetClampedRowOffsetX target_021f5cd8
#define GetClampedRowOffsetY target_021f5d20
#define DivideRowOffsetX target_021f5c98
#define DivideRowOffsetY target_021f5cb8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
u16 *GetTouchHistoryEntry(u8 *tbl, int k);
s32 GetClampedRowOffsetX(u8 *o, int v);
s32 GetClampedRowOffsetY(u8 *o, int v);
s32 DivideRowOffsetX(u8 *o, int v);
s32 DivideRowOffsetY(u8 *o, int v);
int GetTouchYRelative_021e5dbc(u8 *p, int k);
int _s32_div_f(int num, int den);
void ClampInt_021e4664(s32 *v, s32 lo, s32 hi);

extern u8 target_020c97d8[];
extern u8 target_020c975c[];
}

#define O8(off) (*(u8 *)(o + (off)))
#define O32(off) (*(s32 *)(o + (off)))
#define STATE O32(0x1cd94)
#define XARG(p, k) ((s16)(*GetTouchHistoryEntry(target_020c97d8, (k)) - *(s16 *)((p) + 0x10)))

extern "C" void ov017_021e69cc_usa_Function(u8 *o, u8 *p)
{
    int k;
    s32 x, y, sc, w, h;

    if (O8(0x1cda0) == 0 || O8(0x1cda3) == 0)
        return;
    k = p[0x1e];
    x = GetClampedRowOffsetX(o, XARG(p, k));
    y = GetClampedRowOffsetY(o, GetTouchYRelative_021e5dbc(p, k));
    sc = O32(0x1dd84);
    w = sc * O32(0x1dd5c);
    if (w > O32(0x1dddc))
        w = O32(0x1dddc);
    h = sc * O32(0x1dd60);
    if (h > O32(0x1dde0))
        h = O32(0x1dde0);
    w = _s32_div_f(w, sc);
    h = _s32_div_f(h, sc);

    switch (STATE) {
    case 4:
    case 6:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        O32(0x1dd7c) = 0;
        O32(0x1dd80) = 0;
        if (x <= O32(0x1dd64) - w / 2 - 1)
            O32(0x1dd7c) = -1;
        if (x > O32(0x1dd64) + w / 2 - 1)
            O32(0x1dd7c) = 1;
        if (y <= O32(0x1dd68) - h / 2 - 1)
            O32(0x1dd80) = -1;
        if (y > O32(0x1dd68) + h / 2 - 1)
            O32(0x1dd80) = 1;
        break;
    }

    switch (STATE) {
    case 3:
    case 19:
        O32(0x1dda8) = x;
        O32(0x1ddac) = y;
        return;
    case 2:
    case 17:
        O32(0x1dda8) = DivideRowOffsetX(o, XARG(p, k));
        O32(0x1ddac) = DivideRowOffsetY(o, GetTouchYRelative_021e5dbc(p, k));
        return;
    case 4:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        O32(0x1dda8) = x;
        O32(0x1ddac) = y;
        ClampInt_021e4664((s32 *)(o + 0x1dda8), O32(0x1dd64) - w / 2, O32(0x1dd64) + w / 2 - 1);
        ClampInt_021e4664((s32 *)(o + 0x1ddac), O32(0x1dd68) - h / 2, O32(0x1dd68) + h / 2 - 1);
        return;
    case 6: {
        u32 v;
        O8(0x1cd9e) = 1;
        O32(0x1ddcc) = x - O32(0x1ddc4);
        O32(0x1ddd0) = y - O32(0x1ddc8);
        v = target_020c975c[0x78] ? *(u32 *)target_020c975c : 0;
        if (v & 0x300) {
            O32(0x1ddcc) = (O32(0x1ddcc) + 4) & ~7;
            O32(0x1ddd0) = (O32(0x1ddd0) + 4) & ~7;
        }
        return;
    }
    }
}
