typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
struct Dates { int w1, d1, m1, y1, w0, d0, m0, y0; };
extern "C" {
u8 *target_021eb42c(void *, int, int, int);
void target_0200ea20(void *, int);
void target_02011960(void *, int, int);
void target_021e8b3c(void *, u16, void *, void *);
void target_021e8bb0(void *, int, int, int, void *, void *);
void target_0200131c(u16, int *, int *, int *, int *);
void target_021e8d14(void *);
extern int target_021a2c7c;
extern int target_021a2cc0;
extern u8 target_021a2d24[];
extern u8 target_021ed2d0[], target_021ed2dc[], target_021ed2e8[], target_021ed2f4[], target_021ed300[];
}
struct Cell { u8 pad0[0x14]; u16 h; u8 pad16[0x20 - 0x16]; u8 flags; u8 rest[0x170 - 0x21]; };
struct Big { u8 pad0[0x6c74]; Cell objs[25]; u8 pad9064[0x913c - 0x9064]; Cell cells[20]; };
#define B(o) (&S->objs[((o) - 0x6c74) / 0x170])
#define H16(o) (S->objs[((o) - 0x6c74) / 0x170].h)
#define CELL(n) (&S->cells[n])

extern "C" void ov002_021e8550_usa_Function(Big *S)
{
    u8 sel = 0;
    u16 prev = 0;
    int one = target_021a2c7c == 1 ? 1 : 0;
    for (int i = 0; i < 10; i++) {
        u8 *e = target_021eb42c(S, target_021a2c7c, target_021a2cc0, i);
        int j = i + 10;
        if (e == 0 || (s8)e[1] == -1) {
            Cell *c = CELL(i);
            target_0200ea20(c, 1);
            target_02011960(c, target_021a2c7c == 0 ? 2 : one, 0);
            c->flags |= 0x80;
            target_0200ea20(CELL(j), 0);
        } else {
            Cell *c = CELL(i);
            target_0200ea20(c, 1);
            target_02011960(c, (s8)e[0], 0);
            c->flags &= ~0x80;
            u16 h = *(u16 *)(e + 2);
            if (h != prev) { prev = h; sel = (u8)i; }
            target_0200ea20(CELL(j), 1);
            target_02011960(CELL(j), 0, sel);
        }
    }
    int k;
    u16 days = *(u16 *)(target_021a2d24 + 0x26);
    int flag = 0;
    for (k = 9; k <= 0x18; k++) target_0200ea20(&S->objs[k], 0);
    switch (target_021a2cc0) {
    case 0: {
        if (days != 0) {
            target_021e8b3c(S, (u16)(days - 1), B(0x7c44), target_021ed2d0);
            target_02011960(B(0x7964), 0, 2);
            target_02011960(B(0x7ad4), 0, 0);
        } else {
            target_021e8bb0(S, 0x63, 0xc, 0x1f, B(0x7c44), target_021ed2d0);
            target_02011960(B(0x7964), 0, 1);
            target_02011960(B(0x7ad4), 0, 9);
        }
        target_0200ea20(B(0x7964), 1);
        H16(0x7964) = 0x76;
        target_0200ea20(B(0x7ad4), 1);
        H16(0x7ad4) = 0x7a;
        break;
    }
    case 1: {
        Dates t;
        t.y0 = 0; t.m0 = 1; t.d0 = 1; t.w0 = 0;
        t.y1 = 0; t.w1 = 0; t.m1 = 1; t.d1 = 1;
        target_0200131c(days, &t.y0, &t.m0, &t.d0, &t.w0);
        int w = t.w0;
        int start = days - (w == 0 ? 7 : w);
        if (start - 6 >= 0 && start >= 0) {
            target_0200131c((u16)(start - 6), &t.y0, &t.m0, &t.d0, &t.w0);
            target_0200131c((u16)start, &t.y1, &t.m1, &t.d1, &t.w1);
            flag = t.y0 != t.y1;
            target_02011960(B(0x7964), 0, 2);
            target_02011960(B(0x7ad4), 0, 0);
        } else {
            if (start >= 0) {
                target_0200131c((u16)start, &t.y1, &t.m1, &t.d1, &t.w1);
                t.y0 = t.y1 + 0x63;
                t.m0 = t.m1 + 0xb;
                t.d0 = t.d1 + 0x19;
                flag = 1;
            } else {
                t.y1 = t.y0 + 0x63;
                t.m1 = t.m0 + 0xb;
                t.d1 = t.d0 + 0x1f - (w == 0 ? 7 : w);
                t.y0 = t.y1;
                t.m0 = t.m1;
                t.d0 = t.d1 - 6;
            }
            target_02011960(B(0x7964), 0, 1);
            target_02011960(B(0x7ad4), 0, 9);
        }
        target_02011960(B(0x84e4), 0, 2);
        target_02011960(B(0x8654), 0, 0);
        if (!flag) {
            target_021e8bb0(S, t.y0, t.m0, t.d0, B(0x7c44), target_021ed2dc);
            target_021e8bb0(S, t.y1, t.m1, t.d1, B(0x87c4), target_021ed2e8);
            target_0200ea20(B(0x87c4), 0);
            target_0200ea20(B(0x8934), 0);
            target_0200ea20(B(0x7964), 1);
            H16(0x7964) = 0x60;
            target_0200ea20(B(0x7ad4), 1);
            H16(0x7ad4) = 0x64;
        } else {
            target_021e8bb0(S, t.y0, t.m0, t.d0, B(0x7c44), target_021ed2f4);
            target_021e8bb0(S, t.y1, t.m1, t.d1, B(0x87c4), target_021ed300);
            target_0200ea20(B(0x7964), 1);
            H16(0x7964) = 0x6a;
            target_0200ea20(B(0x7ad4), 1);
            H16(0x7ad4) = 0x6e;
            target_0200ea20(B(0x84e4), 1);
            H16(0x84e4) = 0xab;
            target_0200ea20(B(0x8654), 1);
            H16(0x8654) = 0xaf;
        }
        break;
    }
    case 2:
        break;
    }
    target_02011960(B(0x77f4), target_021a2cc0, flag);
    target_021e8d14(S);
}
