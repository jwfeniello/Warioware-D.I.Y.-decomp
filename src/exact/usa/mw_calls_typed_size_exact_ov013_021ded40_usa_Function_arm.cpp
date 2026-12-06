// NAME: mw_calls_typed_size_ov013_021ded40_usa_Function_arm
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;

typedef void (*VFn)(void *, s32);

struct Row { s8 cell[8][32]; u8 pad[0x14]; };
struct G { u8 pad0[0x100]; u8 f100; u8 pad101; u8 f102; u8 pad103[4]; Row rows[1]; };

struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};

struct Self {
    u8 *vptr;
    u8 pad4[0x34];
    u8 obj38[0x30c8 - 0x38];
    u8 ent[0x6d10 - 0x30c8];
    u8 o6d10[0x24];
    u8 o6d34[0xc670 - 0x6d34];
    s32 oc670;
    u8 padc674[0x18628 - 0xc674];
    u8 o18628;
    u8 pad18629[3];
    u8 o1862c[0xc];
    s32 o18638;
    u8 pad1863c[8];
    u8 o18644;
};

#define P(o) ((u8 *)self + (o))
#define VBASE_ARG() (*(s32 *)(P(*(s32 *)(*(u8 **)self - 0xc)) + 0x1c))

extern "C" {
void target_02038cf0(...);
void target_02034728(...);
void target_021e1d4c(...);
void target_021e1e60(...);
void target_021e177c(...);
void target_021e1890(...);
void target_02011960(...);
void target_0200d814(...);
void target_0200d730(...);
void target_020346e8(...);
void target_0200aa2c(...);
void target_02038d04(...);
void target_02038d8c(...);
void target_02039d4c(...);

extern G *target_021cb850;

void ov013_021ded40_usa_Function(Self *self)
{
    target_02038cf0(self);
    if (self->o18628 != 0) {
        target_02034728(self->o1862c, VBASE_ARG());
        target_021e1d4c(self);
        target_021e1e60(self);
    }
    if (self->o18644 != 0) {

        s32 row;
        Row *rw;
        s32 v;
        s32 flag;
        s32 n;
        s32 i;
        s32 col;
        G *g;
        G **gp;
        v = self->o18638;
        row = v / 32;
        col = v % 32;
        gp = &target_021cb850;
        g = *gp;
        n = g->f102;
        rw = &g->rows[row];
        flag = 0;
        if (n == 0)
            n = 1;
        if (v < n * 32) {
            for (i = 0; i < 4; i++) {
                s32 c = rw->cell[i][col];
                if (c != -1) {
                    target_021e177c(self, row, i + 0xb, i, c);
                    flag = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                s32 c = rw->cell[i + 4][col];
                if (c != -1) {
                    target_021e1890(self, row, 0xf, c);
                    flag = 1;
                }
            }
        }
        if (flag) {
            s32 m = 0;
            if ((*gp)->f100 != 0)
                m = 3;
            target_02011960(self->o6d10, 0, m + 2);
            target_0200d814(self->o6d34);
            target_0200d730(self->o6d34, 0, -1);
            target_0200d730(self->o6d34, 9, (s16)(m + 0x4d));
            target_02034728(self->o1862c, 0);
        }
        if (self->o18638 >= n * 32)
            target_020346e8(self->o1862c, 0);
    }
    {
    s32 k;
    s32 r2 = self->o18638 / 32;
    for (k = 0; k < 0x18; k++) {
        int sel;
        u8 *e = P(0x30c8) + k * 0x170;
        sel = 0;
        if ((u16)(s16)(*(s16 *)(e + 0x140) - 0x63) <= 1)
            sel = 1;
        if (k == r2) {
            target_02011960(P(0x7a40) + k * 0x170, 0, 1);
            if (sel)
                target_0200aa2c(e + 0xc8, 0x64);
            else
                target_0200aa2c(e + 0xc8, 0x62);
        } else {
            target_02011960(P(0x7a40) + k * 0x170, 0, 0);
            if (sel)
                target_0200aa2c(e + 0xc8, 0x63);
            else
                target_0200aa2c(e + 0xc8, 0x61);
        }
    }
    }
    {
        Obj *obj = (Obj *)P(0x38);
        obj->f3(VBASE_ARG());
    }
    target_02038d04(self);
    target_02038d8c(self);
    if (self->oc670 == 0)
        target_02039d4c(self, 1);
}
}
