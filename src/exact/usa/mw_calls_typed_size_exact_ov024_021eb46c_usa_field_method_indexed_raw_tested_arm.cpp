typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Sprite {
    u8 pad0[0x14];
    s16 x;
    s16 y;
    u8 pad18[0xb0];
    u8 anim[0xa4];
    u16 f16c;
    u16 pad16e;
};
struct Pair { s32 a; s32 b; };
struct Self {
    u8 pad0[0x2704];
    u8 list[0x42304 - 0x2704];
    Pair p304;
    u8 pad30c[8];
    Pair p314;
    u8 pad31c[8];
    Pair p324;
    u8 pad32c[0x42d68 - 0x4232c];
    Sprite a[3];
    Sprite b;
    Sprite c[2];
    Sprite d;
    Sprite e;
    Sprite f[4];
    Sprite g;
    Sprite h;
    Sprite i[2];
    Sprite j;
    Sprite k;
    u32 x748;
    u8 pad74c[0x10];
    s32 idx;
    s32 x760;
    s32 x764;
    u8 pad768[0x45bc0 - 0x44768];
    u8 flag0;
    u8 flag1;
    u8 pad5bc2[10];
    Sprite m[5];
    u8 tail[4];
};
struct TblEntry { u32 a; u16 *p; u32 c; };
struct Gfx {
    u8 pad0[0x30];
    u32 x30;
    u32 x34;
    u8 pad38[0x30];
    u32 x68;
    u32 x6c;
    u8 pad70[0xe8];
    u32 x158;
    u32 x15c;
    u8 pad160[0x30];
    u32 x190;
    u32 x194;
    u8 pad198[0x4c];
    u32 x1e4;
    u32 x1e8;
};

extern "C" s32 target_02007eb0(s32);
extern "C" void target_02007b0c(TblEntry *, void *, s32);
extern "C" Gfx target_020c94f4;
extern "C" TblEntry target_021a0a6c[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_021a0b70[];
extern "C" void *target_021f04b8[];
extern "C" u8 target_021f18a0[];
extern "C" u8 target_021f2df0[];
extern "C" u8 target_021fef20[];
extern "C" void target_02005bb0(void *, s32);
extern "C" void target_02008ddc(void *, s32, s32);
extern "C" void target_0200aa2c(void *, s32);
extern "C" void target_0200b1c0(void *, s32, void *, s32, s32);
extern "C" void target_0200ea20(Sprite *, s32);
extern "C" int target_02010eb0(void *, Sprite *);
extern "C" void target_020118bc(Sprite *, s32, s32, s32);
extern "C" void target_021eed68(Self *);
extern "C" void target_021ef100(Self *, s32);
extern "C" void target_021ef180(Self *, s32);
extern "C" void target_021ef200(Self *, s32);
extern "C" void target_021ef2e0(Self *, s32);
extern "C" void target_021ef5f8(Self *, s32);
extern "C" void target_021ef748(Self *, s32);
extern "C" void target_021ef77c(Self *, s32);

extern "C" void ov024_021eb46c_usa_field_method_indexed_raw(Self *self)
{
    target_021eed68(self);
    if (self->flag0) {
        target_0200b1c0(target_021a0b70, 0x20, target_021fef20, 0, 0);
    } else {
        target_0200b1c0(target_021a0b70, 0x10, target_021f2df0, 0, 0);
        target_0200b1c0(target_021a0b70, 0x20, target_021fef20, 0, 0);
    }
    target_02007b0c(&target_021a0a6c[target_02007eb0(0x14)], target_021f18a0, 0);
    target_02007b0c(&target_021a0a6c[target_02007eb0(0x24)], target_021f18a0, 0);
    if (!self->flag1) {
        target_02007b0c(&target_021a0a6c[target_02007eb0(0x18)], target_021f04b8[self->idx], 0);
    }
    target_02007b0c(&target_021a0a6c[target_02007eb0(0x28)], target_021f04b8[self->idx], 0);
    { TblEntry *e = &target_021a0a6c[target_02007eb0(0x14)]; *e->p = 0; }
    { TblEntry *e = &target_021a0a6c[target_02007eb0(0x24)]; *e->p = 0; }
    self->flag0 = 0;
    self->flag1 = 0;
    {
        int n;
        for (n = 0; n < 3; n++) {
            Sprite *s = &self->a[n];
            target_020118bc(s, self->p314.a, self->p314.b, 0);
            self->a[n].f16c = 0x28;
            target_0200aa2c(s->anim, 0xd);
            self->a[n].x = 0xca - (2 - n) * 0x1a;
            self->a[n].y = 0xaa;
        }
    }
    target_0200ea20(&self->a[0], 0);
    target_0200ea20(&self->a[1], 0);
    target_0200ea20(&self->a[2], 1);
    target_020118bc(&self->b, self->p314.a, self->p314.b, 0);
    self->b.f16c = 0x28;
    target_0200aa2c(self->b.anim, 0x1d);
    self->b.x = 0x80;
    self->b.y = 0x72;
    target_020118bc(&self->c[0], self->p314.a, self->p314.b, 0);
    target_0200aa2c(self->c[0].anim, 1);
    self->c[0].f16c = 0x28;
    target_020118bc(&self->c[1], self->p304.a, self->p304.b, 0);
    target_0200aa2c(self->c[1].anim, 1);
    self->c[1].f16c = 0x18;
    {
        int n;
        for (n = 0; n < 2; n++) {
            target_0200ea20(&self->c[n], 0);
        }
    }
    target_021ef748(self, 0x72);
    target_020118bc(&self->d, self->p314.a, self->p314.b, 0);
    self->d.f16c = 0x28;
    target_0200aa2c(self->d.anim, 0xc);
    self->d.x = 0x2a;
    self->d.y = 0x16;
    target_020118bc(&self->e, self->p314.a, self->p314.b, 0);
    self->e.f16c = 0x28;
    target_0200aa2c(self->e.anim, 0x17);
    self->e.x = 0xe5;
    self->e.y = 0xb2;
    target_020118bc(&self->f[0], self->p314.a, self->p314.b, 0);
    target_020118bc(&self->f[1], self->p314.a, self->p314.b, 0);
    target_0200aa2c(self->f[0].anim, 9);
    target_0200aa2c(self->f[1].anim, 9);
    self->f[0].f16c = 0x28;
    self->f[1].f16c = 0x28;
    target_020118bc(&self->f[2], self->p304.a, self->p304.b, 0);
    target_020118bc(&self->f[3], self->p304.a, self->p304.b, 0);
    target_0200aa2c(self->f[2].anim, 0x10);
    target_0200aa2c(self->f[3].anim, 0x10);
    self->f[2].f16c = 0x18;
    self->f[3].f16c = 0x18;
    {
        int n;
        for (n = 0; n < 4; n++) {
            target_0200ea20(&self->f[n], 0);
        }
    }
    target_021ef77c(self, 0x280);
    target_020118bc(&self->g, self->p314.a, self->p314.b, 0);
    self->g.f16c = 0x28;
    target_0200aa2c(self->g.anim, 0x18);
    self->g.x = 0x80;
    self->g.y = 0x7a;
    target_0200ea20(&self->g, 0);
    target_020118bc(&self->h, self->p314.a, self->p314.b, 0);
    self->h.f16c = 0x28;
    target_0200ea20(&self->h, 0);
    target_020118bc(&self->i[0], self->p304.a, self->p304.b, 0);
    target_0200aa2c(self->i[0].anim, 0xb);
    self->i[0].f16c = 0x18;
    target_020118bc(&self->i[1], self->p314.a, self->p314.b, 0);
    target_0200aa2c(self->i[1].anim, 0xb);
    self->i[1].f16c = 0x28;
    {
        int n;
        for (n = 0; n < 2; n++) {
            target_0200ea20(&self->i[n], 0);
        }
    }
    target_020118bc(&self->j, self->p304.a, self->p304.b, 0);
    self->j.f16c = 0x18;
    target_0200aa2c(self->j.anim, 0xc);
    target_0200ea20(&self->j, 0);
    {
        int n;
        for (n = 0; n < 4; n++) {
            target_02010eb0(self->list, &self->f[n]);
        }
    }
    target_02010eb0(self->list, &self->h);
    {
        int n;
        for (n = 0; n < 2; n++) {
            target_02010eb0(self->list, &self->i[n]);
        }
    }
    target_02010eb0(self->list, &self->b);
    {
        int n;
        for (n = 0; n < 2; n++) {
            target_02010eb0(self->list, &self->c[n]);
        }
    }
    target_02010eb0(self->list, &self->d);
    {
        int n;
        for (n = 0; n < 3; n++) {
            target_02010eb0(self->list, &self->a[n]);
        }
    }
    target_02010eb0(self->list, &self->e);
    target_02010eb0(self->list, &self->g);
    target_02010eb0(self->list, &self->j);
    target_020118bc(&self->k, self->p304.a, self->p304.b, 0);
    self->k.f16c = 0x18;
    target_0200ea20(&self->k, 0);
    target_02010eb0(self->list, &self->k);
    target_020118bc(&self->m[0], self->p324.a, self->p324.b, 0);
    self->m[0].f16c = 0x18;
    target_0200aa2c(self->m[0].anim, 1);
    self->m[0].x = 0x3d;
    self->m[0].y = 0xe;
    target_0200ea20(&self->m[0], 0);
    target_020118bc(&self->m[1], self->p324.a, self->p324.b, 0);
    self->m[1].f16c = 0x18;
    target_0200aa2c(self->m[1].anim, 2);
    self->m[1].x = 0x80;
    self->m[1].y = 0x99;
    target_0200ea20(&self->m[1], 0);
    target_020118bc(&self->m[2], self->p324.a, self->p324.b, 0);
    self->m[2].f16c = 0x18;
    target_0200aa2c(self->m[2].anim, 6);
    self->m[2].x = 0x80;
    self->m[2].y = 0x8e;
    target_0200ea20(&self->m[2], 0);
    target_020118bc(&self->m[3], self->p324.a, self->p324.b, 0);
    self->m[3].f16c = 0x18;
    target_0200aa2c(self->m[3].anim, 7);
    self->m[3].x = 0x4e;
    self->m[3].y = 0x86;
    target_0200ea20(&self->m[3], 0);
    target_020118bc(&self->m[4], self->p324.a, self->p324.b, 0);
    self->m[4].f16c = 0x18;
    target_0200aa2c(self->m[4].anim, 9);
    self->m[4].x = 0xc0;
    self->m[4].y = 0x48;
    target_0200ea20(&self->m[4], 0);
    target_02010eb0(self->list, &self->m[4]);
    target_02010eb0(self->list, &self->m[3]);
    target_02010eb0(self->list, &self->m[2]);
    target_02010eb0(self->list, &self->m[1]);
    target_02010eb0(self->list, &self->m[0]);
    self->x748 = 0;
    target_020c94f4.x30 = 7;
    target_020c94f4.x158 = 7;
    target_020c94f4.x68 = 1;
    target_020c94f4.x6c = 1;
    target_020c94f4.x190 = 1;
    target_020c94f4.x194 = 1;
    target_020c94f4.x34 = 2;
    target_02008ddc(target_021a0af8, 2, 0);
    target_020c94f4.x15c = 2;
    target_02008ddc(target_021a0b48, 2, 0);
    self->x760 = -1;
    self->x764 = -1;
    target_021ef100(self, -1);
    target_021ef200(self, 0);
    target_021ef180(self, -1);
    target_021ef2e0(self, 0);
    target_021ef5f8(self, 1);
    target_020c94f4.x1e8 = 0;
    target_020c94f4.x1e4 = 0;
    target_02005bb0(self->tail, 0);
}
