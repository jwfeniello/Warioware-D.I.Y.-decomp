typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
struct Str { u8 d[0x14]; void **vt; };
struct Res { u8 d[0x10]; };
extern "C" {
void target_0200ea20(void *, int);
void target_0200ee2c(void *, int);
int target_021eb9d4(void *);
void target_021eb5e4(void *, int, int);
void target_021eba74(void *, int, int);
u8 *target_021eb42c(void *, int, int, int);
int target_021eb548(void *, void *);
void target_02011960(void *, int, int);
void target_0208b098(Str *, u32, int, int, int);
void target_0203734c(Res *, Str *, void *, int, int);
void target_021e8dd8(void *, Res *, void *, int);
void target_01ff87cc(void *, int, int);
extern u8 target_021ef7c0[];
extern u8 target_021a0a38[];
}
#define B(o) ((u8 *)self + (o))
#define T(o) (*(u32 *)(target_021ef7c0 + (o)))
#define CELL(n) (B(0x2834) + (n) * 0x170)

extern "C" void ov002_021e78b4_usa_Function(void *self)
{
    target_0200ea20(B(0x275c), 1);
    target_0200ee2c(B(0x275c), 1);
    *(u32 *)B(0x27b8) = T(0x1b8);
    *(u32 *)B(0x27bc) = T(0x1bc) - 0x70;
    while (target_021eb9d4(self)) target_021eb5e4(self, 0, 0);
    target_021eba74(self, 0, 0);
    u8 sel = 0;
    u32 prev = 0;
    for (int i = 0; i < 5; i++) {
        u8 *e = target_021eb42c(self, 0, 0, i);
        if (!target_021eb548(self, e)) {
            target_0200ea20(CELL(i + 10), 0);
            target_0200ea20(CELL(i), 0);
            target_0200ea20(CELL(i + 5), 0);
            continue;
        }
        u16 h = *(u16 *)(e + 2);
        if (h != prev) { prev = h; sel = (u8)i; }
        target_0200ea20(CELL(i + 10), 1);
        target_02011960(CELL(i + 10), 0, sel);
        target_0200ea20(CELL(i), 1);
        target_02011960(CELL(i), (s8)e[0], 0);
        int mark = 0;
        u32 prev2 = 0;
        u32 sel2 = 0;
        for (int j = 0; j < 5; j++) {
            u8 *o = B(0x2dc84) + j * 0x30;
            if (!target_021eb548(self, o)) continue;
            u16 h2 = *(u16 *)(o + 2);
            if (h2 != prev2) { prev2 = h2; sel2 = j & 0xff; }
            if ((s8)o[0] == (s8)e[0] && (s8)o[1] == (s8)e[1]) {
                if (sel > sel2) mark = 2;
                else if (sel == sel2) mark = 1;
                break;
            }
        }
        target_02011960(CELL(i + 5), 0, mark);
    }
    Str s;
    Res r;
    target_0208b098(&s, *(u32 *)B(0x268c), 0x17, 0x11, 4);
    target_0203734c(&r, &s, target_021a0a38, 0, 0);
    ((void (*)(Str *, int))s.vt[1])(&s, 0);
    for (int k = 0; k < 5; k++) target_021e8dd8(self, &r, target_021eb42c(self, 0, 0, k), k);
    target_01ff87cc(B(0x2688), 0x27, 0x20);
}
