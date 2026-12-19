/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepAnimationPlayer ov017_021ee86c_usa_field_method_indexed_raw
#define SetControlVisibility target_0200ea20
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define SetSpriteAnimationIndex target_0200aa2c
#define GetObjectArtRate target_020310a4
#define GetObjectArtFrameCount target_02031458
#define gSaveWriteRecord target_021cb850
#define gGraphicsEditFrame target_021a2c88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

extern "C" u32 GetObjectArtFrameCount(s32, s32, s32);
extern "C" s32 GetObjectArtRate(s32, s32, s32);
extern "C" s32 gSaveWriteRecord[];
extern "C" s32 gGraphicsEditObject;
extern "C" s32 gGraphicsEditAnimation;
extern "C" s32 gGraphicsEditFrame;
extern "C" u32 target_021ff900[];
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, s32);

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

/* Step of the animation player on the top screen: shows the cel that the
 * play clock has reached at the animation's speed, and marks its number;
 * while it does not play, the cel being edited. */
extern "C" void StepAnimationPlayer(Scene *self)
{
    u32 cur = self->counter;
    s32 *g = gSaveWriteRecord;
    u32 n;
    u32 d;
    u32 v;
    u32 k;
    s32 i;
    s32 same;

    if ((s32)cur < 0 && (s32)cur >= -0x8000)
        return;
    n = GetObjectArtFrameCount(*g, gGraphicsEditObject, gGraphicsEditAnimation);
    d = target_021ff900[GetObjectArtRate(*g, gGraphicsEditObject, gGraphicsEditAnimation)];
    v = cur % (d * n);
    self->counter = v;
    SetSpriteAnimationIndex(self->slots[4].b,
                    (s16)(GetObjectArtRate(*g, gGraphicsEditObject, gGraphicsEditAnimation) + 0xc5));
    self->slots[4].b2c = 0;
    SetControlVisibility(self->slots[4].a, self->da9 == 0);
    SetControlVisibility(self->slots[5].a, self->da8 != 0 && self->da9 == 0);
    for (i = 0; i < 4; i++) {
        Slot *s = &self->slots[i];
        SetControlVisibility(s->a, self->da9 == 0);
        SetSpriteAnimationIndex(s->b, (s16)(i < (s32)n ? i + 0x3b : i + 0x43));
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
        SetControlVisibility(&self->panels[i], same == 0);
    if (self->da8 != 0 || self->da9 == 0) {
        Slot *s;
        k = (v / d) % n;
        SetControlVisibility(&self->panels[k], 1);
        s = &self->slots[k];
        SetSpriteAnimationIndex(s->b, (s16)(k + 0x3f));
        return;
    }
    SetControlVisibility(&self->panels[gGraphicsEditFrame], 1);
}
