typedef unsigned char u8;

struct Cue {
    int frame;
    int a;
    int b;
    int c;
    int d;
};

extern "C" {
extern Cue target_021eff84[];
extern Cue target_021f00c4[];

extern u8 target_020c97d8[];
extern u8 target_021a0a6c[];
extern u8 target_021a0b70[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_0221c9f0[];
extern u8 target_0221d488[];
extern u8 target_0221cb38[];
extern u8 target_0221cf0c[];
extern u8 target_021f2df0[];
extern u8 target_021f18a0[];
extern u8 *target_021f04b8[];
void target_021ef100(u8 *self, int v);
void target_021ef200(u8 *self, int v);
void target_021ef180(u8 *self, int v);
void target_021ef2e0(u8 *self, int v);
void target_021ef5f8(u8 *self, int v);
void target_021eef68(u8 *self, int v);
int target_020059d8(u8 *pad);
void target_02005ba4(u8 *p, int v);
void target_02005bb0(u8 *p, int v);
void target_02005b84(u8 *p, int v);
void target_0200aa2c(u8 *anim, int id);
void target_0200ea20(u8 *sprite, int visible);
int target_02007eb0(int id);
void target_02007b0c(u8 *slot, u8 *data, int flag);
void target_0200b1c0(u8 *a, int b, u8 *c, int d, int e);
void target_02008a28(int id, u8 *data, int a, int b);
void target_02008fac(u8 *a, int b, u8 *c);
void target_0200d814(u8 *p);
void target_0200d75c(u8 *p, int a, int b, int c, int d, int e);
}

struct Disp {
    u8 pad10[0x10];
    int f10;
    u8 padc8[0xb4];
    int fc8;
    u8 pad118[0x4c];
    int f118;
    int f11c;
    u8 pad12c[0xc];
    int f12c;
    u8 pad138[0x8];
    int f138;
    u8 pad1f0[0xb4];
    int f1f0;
    u8 pad240[0x4c];
    int f240;
    int f244;
    u8 pad254[0xc];
    int f254;
};
extern "C" Disp target_020c94f4;
#define I32(p, off) (*(int *)((p) + (off)))
#define S16(p, off) (*(short *)((p) + (off)))
#define SLOT(id) (target_021a0a6c + target_02007eb0(id) * 12)

#define APPLY_CUES(self, table, t)                         \
    do {                                                   \
        int i_;                                            \
        for (i_ = 0; i_ < 16; i_++) {                      \
            if ((t) <= (table)[i_].frame) {                \
                target_021ef100((self), (table)[i_].a);    \
                target_021ef200((self), (table)[i_].b);    \
                target_021ef180((self), (table)[i_].c);    \
                target_021ef2e0((self), (table)[i_].d);    \
                target_021ef5f8((self), 1);                \
                break;                                     \
            }                                              \
        }                                                  \
    } while (0)

extern "C" void ov024_021edbbc_usa_UpdateResultsSequence(u8 *self, int time)
{
    int frame = time >> 12;
    int t;
    int fade = 0;
    int i;

    switch (I32(self, 0x45bc4)) {
    case 0:
        APPLY_CUES(self, target_021eff84, frame);
        if (frame >= 0x6e)
            fade = -((frame - 0x6e) << 3);
        break;
    case 1: {
        t = frame - 0x76;
        if (self[0x45bc8] == 0 && target_020059d8(target_020c97d8) != 0) {
            self[0x45bc8] = 1;
            target_02005ba4(self + 0x462fc, 0x12f);
            target_0200aa2c(self + 0x460e4, 8);
            switch (I32(self, 0x411fc)) {
            case 0:
            case 1:
                target_0200aa2c(self + 0x45e04, 3);
                target_0200aa2c(self + 0x46254, 10);
                break;
            case 2:
                target_0200aa2c(self + 0x45e04, 4);
                target_0200aa2c(self + 0x46254, 11);
                break;
            default:
                target_0200aa2c(self + 0x45e04, 5);
                target_0200aa2c(self + 0x46254, 12);
                break;
            }
        }
        if (t >= 0xe6)
            fade = -((t - 0xe6) << 3);
        break;
    }
    case 2: {
        t = frame - 0x166;
        APPLY_CUES(self, target_021f00c4, t);
        break;
    }
    }

    switch (I32(self, 0x45bc4)) {
    case 0:
        if (frame >= 0x76) {
            target_020c94f4.f10 &= ~2;
            target_020c94f4.f138 &= ~2;
            target_020c94f4.fc8 = 0;
            target_020c94f4.f1f0 = 0;
            target_02007b0c(SLOT(0x18), target_0221c9f0, 0);
            target_0200b1c0(target_021a0b70, 0x10, target_0221d488, 0, 1);
            target_02007b0c(SLOT(0x14), target_0221c9f0, 0);
            target_02007b0c(SLOT(0x24), target_0221c9f0, 0);
            target_02008a28(0x16, target_0221cb38, 0, 1);
            target_02008fac(target_021a0af8, 0, self + 0x42d40);
            target_02008a28(0x26, target_0221cf0c, 0, 1);
            target_02008fac(target_021a0b48, 0, self + 0x42d54);
            I32(self, 0x44760) = -1;
            I32(self, 0x44764) = -1;
            I32(self, 0x45bc4) = 1;
            target_0200ea20(self + 0x45bcc, 1);
            target_0200ea20(self + 0x45d3c, 1);
            target_0200ea20(self + 0x45eac, 1);
            target_0200ea20(self + 0x4601c, 1);
            target_0200ea20(self + 0x4618c, 1);
            target_0200ea20(self + 0x445d8, 0);
            target_0200ea20(self + 0x431b8, 0);
            for (i = 0; i < 3; i++)
                target_0200ea20(self + 0x42d68 + i * 0x170, 0);
            target_0200ea20(self + 0x43608, 0);
            target_0200ea20(self + 0x43778, 0);
            target_02005b84(self + 0x411c8, 0x203);
        }
        break;
    case 1:
        if (frame >= 0x166) {
            int limit;
            if (++I32(self, 0x4475c) > 2)
                I32(self, 0x4475c) = 2;
            target_02007b0c(SLOT(0x18), target_021f04b8[I32(self, 0x4475c)], 0);
            target_02007b0c(SLOT(0x28), target_021f04b8[I32(self, 0x4475c)], 0);
            target_0200b1c0(target_021a0b70, 0x10, target_021f2df0, 0, 0);
            target_02007b0c(SLOT(0x14), target_021f18a0, 0);
            target_02007b0c(SLOT(0x24), target_021f18a0, 0);
            I32(self, 0x45bc4) = 2;
            target_0200ea20(self + 0x45bcc, 0);
            target_0200ea20(self + 0x45d3c, 0);
            target_0200ea20(self + 0x45eac, 0);
            target_0200ea20(self + 0x4601c, 0);
            target_0200ea20(self + 0x4618c, 0);
            S16(self, 0x445ec) = 0;
            S16(self, 0x445ee) = 0;
            target_0200d814(self + 0x445fc);
            target_0200d75c(self + 0x445fc, 0, 0x12, 0xbc, 0x92, 0);
            target_0200d75c(self + 0x445fc, 0x3d, 0x12, 0xbc, 0x92, 1);
            target_0200d75c(self + 0x445fc, 0x4b, 0x12, 0x130, 0x92, 1);
            self[0x44604] &= ~2;
            target_0200ea20(self + 0x445d8, 1);
            target_0200ea20(self + 0x445d8, 1);
            target_0200ea20(self + 0x431b8, 1);
            target_0200ea20(self + 0x43608, 1);
            target_0200ea20(self + 0x43778, 1);
            limit = I32(self, 0x411f8);
            if (limit > 999)
                limit = 999;
            target_021eef68(self, limit);
            target_02005bb0(self + 0x462fc, 0);
            target_02005b84(self + 0x411c8, 0x204);
        }
        break;
    case 2:
        break;
    }

    if (fade > 0)
        fade = 0;
    if (fade < -16)
        fade = -16;
    target_020c94f4.f118 = 2;
    target_020c94f4.f11c = 0x16;
    target_020c94f4.f12c = fade;
    target_020c94f4.f240 = 2;
    target_020c94f4.f244 = 0x16;
    target_020c94f4.f254 = fade;
}
