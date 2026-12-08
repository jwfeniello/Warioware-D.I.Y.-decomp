typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

struct Self;
extern "C" {
extern s16 target_021fcef8[];
extern u8 target_021fb398[];
extern u32 target_020bfc00[];
extern u8 target_020ca010[];
extern u8 target_021a2b3c[];
extern s32 target_021a2c40;
extern s32 target_021a2c48;
extern u8 target_02208198[];
extern u8 target_02207dc4[];
extern u8 target_02207820[];
s32 target_0201168c(void *p, int idx);
void target_02037cb4(Self *self, int v, int z);
void target_02037c4c(Self *self, int v, int z);
void target_02005ba4(void *p, int v);
void target_02011960(void *p, int a, int b);
void target_02037d88(void *p, s16 a, s16 b, s16 c, int d, int e);
void target_0200ea20(void *p, int on);
void target_021ea214(Self *self);
void target_020346e8(void *p, int v);
void target_020183dc(void *p);
void target_0200620c(void *p, int a, int b);
void target_021eb160(Self *self);
void target_021e5240(Self *self, void *p);
void target_0200aa2c(void *p, s16 v);
void target_021ea640(Self *self);
void target_0200d814(void *p);
void target_021e9894(Self *self);
void target_021e68f0(Self *self, void *p);
void target_021eb444(Self *self);
void target_02039d3c(Self *self);
}

struct Flag{u8 on:1;u8 rest:7;};
#pragma always_inline on
struct Pos{int v[2];};
struct Sub{u8 pad[0x2c];Flag fl;};
struct Panel{u8 b[0x3b8];};
struct Widget{u8 pad[0x164];unsigned short low:10,priority:2,high:4;u8 tail[10];};
struct Self{u8 pad0[0x44];int f44;u8 pad1[0x4c];Pos pos;u8 pad2[0x257c];Flag fl2618;u8 pad3[0xa9];s16 kind;s16 mode;u8 pad4[0x60a];Flag fl2cd0;u8 pad5[0xa9];s16 kind2;u8 pad6[0x56c];Flag fl32e8;u8 pad7[0x16f];Flag fl3458;u8 pad8[0x16f];Flag fl35c8;u8 pad9[0x16f];Flag fl3738;u8 pad10[0x16f];Flag fl38a8;u8 pad11[0x16f];Flag fl3a18;u8 pad12[0x16f];Flag fl3b88;u8 pad13[0x16f];Flag fl3cf8;u8 pad14[0x16f];Flag fl3e68;u8 pad15[0x16f];Flag fl3fd8;u8 pad16[0x16f];Flag fl4148;u8 pad17[0x16f];Flag fl42b8;u8 pad18[0x38f];u8* table;u8 pad19[0x520];Sub sub;u8 pad20[0x64f3];Widget widgets[0x7f];u8 pad21[0x19c];Flag fl168b8;u8 pad22[0x3b03];Panel panels[3];u8 pad23[0x1085c];int f2b740;int f2b744;s16 f2b748;u8 padend[0x8b6];};

#define A(off) ((u8 *)self + (off))
extern "C" void ov018_021e48b0_usa_Function(Self *self)
{
    s32 v;
    s16 kind;
    int i;

    v = target_0201168c(A(0x25ec), self->kind);
    if (self->kind == 2)
        v = target_0201168c(A(0x2ca4), self->kind2);
    if (self->f2b744 != 2) {
        target_02037cb4(self, v, 0);
        self->f2b744 = 0;
    } else {
        target_02037c4c(self, v, 0);
    }
    target_02005ba4(A(0x2347c), 5);
    target_02011960(A(0x342c), 0, 0);
    {
    target_02037d88(A(0x2207c), ((s16 *)(target_021fb398 + self->kind * 64))[4], ((s16 *)(target_021fb398 + self->kind * 64))[1], (s16)(((s16 *)(target_021fb398 + self->kind * 64))[2] + 0xc0), target_021fcef8[1], target_021fcef8[2]);
    }
    self->fl3fd8.on = 0;
    self->fl4148.on = 0;
    self->fl42b8.on = 0;
    self->fl3a18.on = 1;
    self->fl3cf8.on = 1;
    self->fl3e68.on = 1;
    self->fl168b8.on = 1;
    target_0200ea20(self->panels[0].b, 0);
    target_0200ea20(self->panels[1].b, 0);
    target_0200ea20(self->panels[2].b, 0);

    self->pos = *(Pos *)target_020bfc00;
    Sub *f = &self->sub;
    if (f->fl.on) {
        self->fl35c8.on = 1;
        self->fl3738.on = 1;
        self->fl38a8.on = 1;
    }
    for (i = 0; i < 0x7f; i++)
        { Widget *w = &self->widgets[i]; w->priority = 0; }
    target_021ea214(self);

    if (self->mode == 3) {
        target_020346e8(A(0x2be4c), 0);
        target_020183dc(A(0x2bf78));
        target_0200620c(target_020ca010, 0x7f, 1);
        target_021a2b3c[5] &= ~0x20;
        target_02011960(A(0x64f4), 0, target_021a2c40 == 1 ? 3 : 0);
        target_021eb160(self);
        if ((u32)(self->f2b740 - 1) <= 1)
            target_021e5240(self, A(0x44d4));
        target_0200aa2c(A(0x470c), 0xdd);
        self->table = target_02208198;
        target_021ea640(self);
    }

    kind = self->kind;
    switch (kind) {
    case 2:
        target_0201168c(A(0x2ca4), self->kind2);
        self->fl2618.on = 0;
        self->fl2cd0.on = 1;
        self->fl32e8.on = 0;
        self->fl3458.on = 1;
        self->fl3a18.on = 0;
        self->fl35c8.on = 0;
        self->fl3738.on = 0;
        self->fl38a8.on = 0;
        self->fl3b88.on = 0;
        self->fl3cf8.on = 1;
        target_021ea640(self);
        break;
    case 3:
        target_020346e8(A(0x2be4c), -20);
        target_0200d814(A(0x6518));
        target_02011960(A(0x64f4), 0, 6);
        target_021eb160(self);
        if ((u32)(self->f2b740 - 1) <= 1)
            target_021e5240(self, A(0x44d4));
        target_02037cb4(self, v, 0);
        self->table = target_02207dc4;
        target_02011960(A(0x4644), 2, 0);
        target_0200ea20(self->panels[0].b, 0);
        target_021ea640(self);
        self->f44 = 0;
        {
        Pos p = *(Pos *)(target_02207820 + 0x398);
        p.v[1] -= 0x70;
        self->pos = p;
        }
        self->fl2618.on = 0;
        target_0200ea20(A(0x2b30), 0);
        self->fl32e8.on = 0;
        self->fl3458.on = 1;
        self->fl35c8.on = 0;
        self->fl3738.on = 0;
        self->fl38a8.on = 0;
        self->fl3a18.on = 0;
        self->fl3cf8.on = 0;
        self->fl3b88.on = 0;
        target_021e9894(self);
        self->fl168b8.on = 0;
        if (!f->fl.on)
            target_021e68f0(self, A(0x4fbc));
        target_0200aa2c(A(0x51f4), (s16)(target_021a2c48 * 3 + 0x116));
        for (i = 0; i < 0x7f; i++)
            { Widget *w = &self->widgets[i]; w->priority = 1; }
        break;
    default:
        self->f2b748 = kind;
    }
    target_021eb444(self);
    target_02039d3c(self);
}
typedef char chk1[(int)&((Self*)0)->widgets == 0xb08c ? 1 : -1];typedef char chk2[(int)&((Self*)0)->f2b748 == 0x2b748 ? 1 : -1];
