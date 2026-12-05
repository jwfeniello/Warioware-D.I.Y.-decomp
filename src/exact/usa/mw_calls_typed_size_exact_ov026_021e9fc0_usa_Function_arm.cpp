typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

struct Entry { u32 a; u16 *p; u32 c; };
struct Obj { u8 spr[0xc8]; u8 anim[0xa8]; };
struct Self {
    u8 pad0[0x411f4]; s32 count; u8 pad1[0x42a34 - 0x411f8]; Obj objs[9]; Obj pair[2];
    u8 pad2[0x43e54 - 0x43a04]; s32 mode; u8 pad3[0x43e66 - 0x43e58]; u8 flag;
};
struct Regs { u8 p0[0x10]; u32 f10; u8 p1[0x138 - 0x14]; u32 f138; };

extern "C" void target_0200136c(void *);
extern "C" u8 target_021eda88[];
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
extern "C" Regs target_020c94f4;

extern "C" void ov026_021e9fc0_usa_Function(Self *self)
{
    s32 i;

    target_020c94f4.f10 &= ~1;
    target_020c94f4.f138 &= ~1;
    target_020c94f4.f10 |= 2;
    target_0200136c(target_021eda88);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x14)], target_021eda94, 0);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x24)], target_021eda94, 0);
    if (target_021e428c(self) == 0) {
        for (i = 0; i < 4; i++) {
            Obj *o = &self->objs[i];
            target_021ec7dc(self, o->anim);
            target_0200ea20(o->spr, 0);
        }
        for (i = 0; i < self->count; i++) {
            if (self->flag != 0)
                target_0200ea20(self->objs[i].spr, 1);
            target_0200aa2c((u8 *)&self->objs[i] + 0xc8, (s16)(target_021ec9dc[self->mode] + 2));
        }
        target_0200aa2c(self->objs[4].anim, target_021ec988[self->mode]);
        target_0200ea20(self->objs[4].spr, 1);
        target_021ec7dc(self, self->objs[4].anim);
        target_0200aa2c(self->objs[7].anim, target_021ec934[self->mode]);
        target_0200ea20(self->objs[7].spr, 1);
        target_021ec7dc(self, self->objs[7].anim);
        target_0200aa2c(self->objs[8].anim, target_021eca00[self->mode]);
        target_0200ea20(self->objs[8].spr, 1);
        target_021ec7dc(self, self->objs[8].anim);
        for (int j = 0; j < 2; j++) {
            Obj *o = &self->pair[j];
            target_0200aa2c(o->anim, (s16)(target_021eca0c[self->mode] + 3));
            target_0200ea20(o->spr, 1);
            target_021ec7dc(self, o->anim);
        }
        target_021ebcac(self);
        target_020c94f4.f10 |= 2;
    } else {
        for (i = 0; i < 4; i++) {
            if (self->flag != 0)
                target_0200ea20(self->objs[i].spr, i < self->count + 1 ? 1 : 0);
            target_0200aa2c((u8 *)&self->objs[i] + 0xc8, target_021ec9dc[self->mode]);
        }
        target_0200aa2c(self->objs[4].anim, target_021ec9e8[self->mode]);
        target_0200aa2c(self->objs[7].anim, target_021ec958[self->mode]);
        target_0200aa2c(self->objs[8].anim, target_021ec9a0[self->mode]);
        for (i = 0; i < 2; i++)
            target_0200aa2c((u8 *)&self->pair[i] + 0xc8, target_021eca0c[self->mode]);
        target_021ebcac(self);
    }
}
