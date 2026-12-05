typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

struct Entry { u32 a; u16 *p; u32 c; };

struct Elem {
    u8 head[0xc8];
    u8 label[0x170 - 0xc8];
};

struct Scene {
    u8 pad0[0x411f4];
    s32 count;
    u8 pad1[0x425e4 - 0x411f8];
    Elem top[3];
    Elem players[4];
    Elem e7, e8, e9, e10, e11;
    Elem pair[2];
    Elem e14, e15;
    u8 pad[0x43e54 - 0x43ce4];
    s32 mode;
    s32 kind;
    u8 pad2[8];
    u8 busy;
    u8 pad3;
    u8 tagged;
};

struct Flags {
    u8 pad[0x10];
    s32 a;
    u8 pad2[0x138 - 0x14];
    s32 b;
};

extern "C" s32 target_02007eb0(s32);
extern "C" void target_02007a58(void *, void *, s32);
extern "C" s32 target_021e428c(void *);
extern "C" void target_021ec7dc(void *, void *);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_021ebcac(void *);
extern "C" Entry target_021a0a6c[];
extern "C" u8 target_021eda94[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec988[];
extern "C" s16 target_021ec934[];
extern "C" s16 target_021eca00[];
extern "C" s16 target_021eca0c[];
extern "C" s16 target_021ec9e8[];
extern "C" s16 target_021ec958[];
extern "C" s16 target_021ec9a0[];
extern "C" Flags target_020c94f4;

#define AT(o) ((u8 *)self + (o))
#define ELEM(o, i) (&((Elem *)AT(o))[i])

extern "C" void ov026_021e9c08_usa_Function(Scene *self)
{
    target_020c94f4.a &= ~1;
    target_020c94f4.b &= ~1;
    target_020c94f4.a |= 2;
    target_02007a58(&target_021a0a6c[target_02007eb0(0x14)], target_021eda94, 0);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x24)], target_021eda94, 0);
    if (target_021e428c(self) == 0) {
        for (s32 i = 0; i < 4; i++) {
            Elem *p = &self->players[i];
            target_021ec7dc(self, p->label);
            target_0200ea20(p, 0);
        }
        for (s32 j = 0; j < self->count; j++) {
            if (self->tagged != 0)
                target_0200ea20(&self->players[j], 1);
            target_0200aa2c(ELEM(0x42a34, j)->label, (s16)(target_021ec9dc[self->mode] + 2));
        }
        target_0200aa2c(self->e7.label, target_021ec988[self->mode]);
        target_0200ea20(&self->e7, 1);
        target_021ec7dc(self, self->e7.label);
        target_0200aa2c(self->e10.label, target_021ec934[self->mode]);
        target_0200ea20(&self->e10, 1);
        target_021ec7dc(self, self->e10.label);
        target_0200aa2c(self->e11.label, target_021eca00[self->mode]);
        target_0200ea20(&self->e11, 1);
        target_021ec7dc(self, self->e11.label);
        for (s32 k = 0; k < 2; k++) {
            Elem *p = &self->pair[k];
            target_0200aa2c(p->label, (s16)(target_021eca0c[self->mode] + 3));
            target_0200ea20(p, 1);
            target_021ec7dc(self, p->label);
        }
        target_021ebcac(self);
        target_020c94f4.a |= 2;
    } else {
        for (s32 i = 0; i < 4; i++) {
            if (self->tagged != 0)
                target_0200ea20(&self->players[i], i < self->count ? 1 : 0);
            target_0200aa2c(ELEM(0x42a34, i)->label, target_021ec9dc[self->mode]);
        }
        target_0200aa2c(self->e7.label, target_021ec9e8[self->mode]);
        target_0200aa2c(self->e10.label, target_021ec958[self->mode]);
        target_0200aa2c(self->e11.label, target_021ec9a0[self->mode]);
        for (s32 k = 0; k < 2; k++)
            target_0200aa2c(ELEM(0x43724, k)->label, target_021eca0c[self->mode]);
        target_021ebcac(self);
    }
}
