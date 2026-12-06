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
struct V { u32 v[2]; };
struct Cell { u8 d[0x170]; };
struct Rec { s8 a; s8 b; u16 h; u8 pad[0x2c]; };
struct Self {
    u8 pad0[0x2688];
    u8 f2688[4];
    u32 f268c;
    u8 pad1[0x275c - 0x2690];
    u8 f275c[0x5c];
    V f27b8;
    u8 pad2[0x2834 - 0x27c0];
    Cell cells[15];
    u8 pad3[0x2dc84 - 0x3dc4];
    Rec recs[5];
};
#define T(o) (*(u32 *)(target_021ef7c0 + (o)))

extern "C" void ov002_021e78b4_usa_Function(Self *self)
{
    target_0200ea20(self->f275c, 1);
    target_0200ee2c(self->f275c, 1);
    V v;
    v.v[0] = T(0x1b8);
    v.v[1] = T(0x1bc) - 0x70;
    self->f27b8 = v;
    for (;;) {
        if (!target_021eb9d4(self)) break;
        target_021eb5e4(self, 0, 0);
    }
    target_021eba74(self, 0, 0);
    u32 sel = 0;
    u32 prev = 0;
    for (int i = 0; i < 5; i++) {
        u8 *e = target_021eb42c(self, 0, 0, i);
        int i10 = i + 10;
        int i5 = i + 5;
        if (!target_021eb548(self, e)) {
            target_0200ea20(&self->cells[i10], 0);
            target_0200ea20(&self->cells[i], 0);
            target_0200ea20(&self->cells[i5], 0);
            continue;
        }
        u16 h = *(u16 *)(e + 2);
        if (h != prev) { prev = h; sel = (u8)i; }
        target_0200ea20(&self->cells[i10], 1);
        target_02011960(&self->cells[i10], 0, sel);
        target_0200ea20(&self->cells[i], 1);
        target_02011960(&self->cells[i], (s8)e[0], 0);
        u8 sel2 = 0;
        u16 prev2 = 0;
        int mark = sel2;
        for (int j = 0; j < 5; j++) {
            Rec *o = &self->recs[j];
            if (!target_021eb548(self, o)) continue;
            u16 h2 = o->h;
            if (h2 != prev2) { prev2 = h2; sel2 = j & 0xff; }
            if (o->a == (s8)e[0] && o->b == (s8)e[1]) {
                if (sel > sel2) mark = 2;
                else if (sel == sel2) mark = 1;
                break;
            }
        }
        target_02011960(&self->cells[i5], 0, mark);
    }
    Str s;
    Res r;
    target_0208b098(&s, self->f268c, 0x17, 0x11, 4);
    target_0203734c(&r, &s, target_021a0a38, 0, 0);
    ((void (*)(Str *, int))s.vt[1])(&s, 0);
    for (int k = 0; k < 5; k++) target_021e8dd8(self, &r, target_021eb42c(self, 0, 0, k), k);
    target_01ff87cc(self->f2688, 0x27, 0x20);
}
