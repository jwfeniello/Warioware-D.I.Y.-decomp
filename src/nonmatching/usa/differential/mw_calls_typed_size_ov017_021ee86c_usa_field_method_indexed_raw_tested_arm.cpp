typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

extern "C" u32 target_02031458(s32, s32, s32);
extern "C" s32 target_020310a4(s32, s32, s32);
extern "C" s32 target_021cb850[];
extern "C" s32 target_021a2bcc;
extern "C" s32 target_021a2c8c;
extern "C" s32 target_021a2c88;
extern "C" u32 target_021ff900[];
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_0200ea20(void *, s32);

struct Panel {
    u8 pad00[0x38];
    s16 x38;
    s16 x3a;
    u8 pad3c[0xd8 - 0x3c];
};

struct Slot {
    u8 a[0xc8];
    u8 b[0x2c];
    u32 b2c;
    u8 rest[0x170 - 0xf8];
};

struct Scene {
    u8 pad0[0xef2c];
    u32 counter;
    u8 pad1[0xeff8 - 0xef30];
    Panel panels[4];
    u8 pad2[0x10a58 - 0xf358];
    Slot slots[6];
    u8 pad3[0x1cda8 - (0x10a58 + 6 * 0x170)];
    u8 da8;
    u8 da9;
};

extern "C" void ov017_021ee86c_usa_field_method_indexed_raw(Scene *self)
{
    u32 cur = self->counter;
    s32 *g = target_021cb850;
    u32 n;
    u32 d;
    u32 v;
    u32 k;
    s32 i;
    s32 same;

    if ((s32)cur < 0 && (s32)cur >= -0x8000)
        return;
    n = target_02031458(*g, target_021a2bcc, target_021a2c8c);
    d = target_021ff900[target_020310a4(*g, target_021a2bcc, target_021a2c8c)];
    v = cur % (d * n);
    self->counter = v;
    target_0200aa2c(self->slots[4].b,
                    (s16)(target_020310a4(*g, target_021a2bcc, target_021a2c8c) + 0xc5));
    self->slots[4].b2c = 0;
    target_0200ea20(self->slots[4].a, self->da9 == 0);
    target_0200ea20(self->slots[5].a, self->da8 != 0 && self->da9 == 0);
    for (i = 0; i < 4; i++) {
        Slot *s = &self->slots[i];
        target_0200ea20(s->a, self->da9 == 0);
        target_0200aa2c(s->b, (s16)(i < (s32)n ? i + 0x3b : i + 0x43));
    }
    {
        Panel *p = self->panels;
        same = 1;
        for (i = 0; i < 3; i++) {
            s32 j = i + 1;
            if (p[i].x38 != p[j].x38 && p[i].x3a != p[j].x3a)
                same = 0;
        }
    }
    for (i = 0; i < 4; i++)
        target_0200ea20(&self->panels[i], same == 0);
    if (self->da8 != 0 || self->da9 == 0) {
        Slot *s;
        k = (v / d) % n;
        target_0200ea20(&self->panels[k], 1);
        s = &self->slots[k];
        target_0200aa2c(s->b, (s16)(k + 0x3f));
        return;
    }
    target_0200ea20(&self->panels[target_021a2c88], 1);
}
