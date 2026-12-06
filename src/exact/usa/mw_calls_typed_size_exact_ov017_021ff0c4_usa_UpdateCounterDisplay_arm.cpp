// NAME: mw_calls_typed_size_ov017_021ff0c4_usa_UpdateCounterDisplay_arm
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

struct Pair { u32 a, b; };

extern "C" {
extern s32 *target_021cb850;
extern s32 *target_021a2ba4;
extern Pair target_020bfc00;
s32 target_02031200(s32 *a, s32 *b, s32 c);
s32 target_02031458(s32 *a, s32 *b, s32 c);
void target_02011960(void *p, int a, int b);
void target_0200ea20(void *p, int on);
void target_0200aa2c(void *p, s16 v);
void target_0200ef44(void *p, int a, int b);
void target_0200f084(void *p, int a, int b, int c, int d);
void target_0200e360(void *p);
void target_0200ee5c(void *p, int a, Pair v);
}

struct Sub { u8 pad[0x14]; u16 v; };
struct Ent { u8 pad0[0x24]; Sub sub; u8 pad3a[0xc8 - 0x3a]; u8 objc8[0x170 - 0xc8]; };
struct Self {
    u8 pad0[0xa280];
    u8 oa280[0xa358 - 0xa280];
    Ent e[4];
    u8 pada918[0xfbcc - 0xa918];
    s32 fbcc;
    s32 fbd0;
};

extern "C" void ov017_021ff0c4_usa_UpdateCounterDisplay(Self *self, int a1, int a2, int a3, int a4)
{
    int f4 = a4;
    s32 n, cnt;

    s32 *volatile *gp = &target_021cb850;
    n = target_02031200(*gp, target_021a2ba4, self->fbd0);
    cnt = target_02031458(*gp, target_021a2ba4, self->fbd0);
    target_02011960(&self->e[0], 0, (cnt >= 1 && f4 == 0) ? cnt - 1 : 4);
    if (n == 0) n = self->fbcc;
    if (f4 != 0) n = self->fbcc * cnt;
    target_0200ea20(&self->e[0], n != 0 ? 1 : 0);
    target_0200ea20(&self->e[1], n != 0 ? 1 : 0);
    target_0200ea20(&self->e[2], n != 0 ? 1 : 0);
    target_0200ea20(&self->e[3], n != 0 ? 1 : 0);
    if (n != 0) {
        Sub *p;
        p = &self->e[1].sub;
        p->v = (cnt == 1 && f4 == 0) ? 0 : 0xb;
        p = &self->e[2].sub;
        p->v = (cnt == 1 && f4 == 0) ? 0 : 0xb;
        p = &self->e[3].sub;
        p->v = (cnt == 1 && f4 == 0) ? 0 : 0xb;
        target_0200aa2c(self->e[1].objc8, (s16)(n % 10 + 0xa9));
        target_0200aa2c(self->e[2].objc8, (s16)(n / 10 % 10 + 0xa9));
        target_0200aa2c(self->e[3].objc8, (s16)(n / 100 % 10 + 0xa9));
        target_0200ea20(&self->e[1], 1);
        target_0200ea20(&self->e[2], n >= 10);
        target_0200ea20(&self->e[3], n >= 100);
    }
    if (a2 != 0) {
        target_0200ef44(self->oa280, 0, a1);
        target_0200f084(self->oa280, 0x48, a1, 8, 4);
        target_0200e360(self->oa280);
    }
    target_0200ee5c(self->oa280, a3, target_020bfc00);
}
