/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateResultsSequence ov024_021edbbc_usa_UpdateResultsSequence
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadPaletteFromBuffer target_02007b0c
#define StartWidgetMotionDefault target_0200d75c
#define ApplySpriteIfEnabled target_02005b84
#define LoadSceneResourceMemory target_0200b1c0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define DecodeClampedDate target_021eff84
#define SelectPrimaryResource target_021ef100
#define SetPrimarySceneVariant target_021ef200
#define SelectLowerBackgroundLayer target_021ef180
#define UpdateLowerBackgroundLayer target_021ef2e0
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define UpdateResultsSpriteAnimation target_021eef68
#define GetInputStateByte810 target_020059d8
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define GetSpriteShapeSizeIndex target_02007eb0
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned char u8;

struct Cue {
    int frame;
    int a;
    int b;
    int c;
    int d;
};

extern "C" {
extern Cue DecodeClampedDate[];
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
void SelectPrimaryResource(u8 *self, int v);
void SetPrimarySceneVariant(u8 *self, int v);
void SelectLowerBackgroundLayer(u8 *self, int v);
void UpdateLowerBackgroundLayer(u8 *self, int v);
void UpdateSceneScrollOffset_021ef5f8(u8 *self, int v);
void UpdateResultsSpriteAnimation(u8 *self, int v);
int GetInputStateByte810(u8 *pad);
void PlaySoundEffect(u8 *p, int v);
void PlaySoundEffectAlt(u8 *p, int v);
void ApplySpriteIfEnabled(u8 *p, int v);
void SetSpriteAnimationIndex(u8 *anim, int id);
void SetControlVisibility(u8 *sprite, int visible);
int GetSpriteShapeSizeIndex(int id);
void LoadPaletteFromBuffer(u8 *slot, u8 *data, int flag);
void LoadSceneResourceMemory(u8 *a, int b, u8 *c, int d, int e);
void LoadSceneBackgroundCharData(int id, u8 *data, int a, int b);
void LoadTileResourceAt(u8 *a, int b, u8 *c);
void UpdateAnimationTimer(u8 *p);
void StartWidgetMotionDefault(u8 *p, int a, int b, int c, int d, int e);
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
#define SLOT(id) (target_021a0a6c + GetSpriteShapeSizeIndex(id) * 12)

#define APPLY_CUES(self, table, t)                         \
    do {                                                   \
        int i_;                                            \
        for (i_ = 0; i_ < 16; i_++) {                      \
            if ((t) <= (table)[i_].frame) {                \
                SelectPrimaryResource((self), (table)[i_].a);    \
                SetPrimarySceneVariant((self), (table)[i_].b);    \
                SelectLowerBackgroundLayer((self), (table)[i_].c);    \
                UpdateLowerBackgroundLayer((self), (table)[i_].d);    \
                UpdateSceneScrollOffset_021ef5f8((self), 1);                \
                break;                                     \
            }                                              \
        }                                                  \
    } while (0)

extern "C" void UpdateResultsSequence(u8 *self, int time)
{
    int frame = time >> 12;
    int t;
    int fade = 0;
    int i;

    switch (I32(self, 0x45bc4)) {
    case 0:
        APPLY_CUES(self, DecodeClampedDate, frame);
        if (frame >= 0x6e)
            fade = -((frame - 0x6e) << 3);
        break;
    case 1: {
        t = frame - 0x76;
        if (self[0x45bc8] == 0 && GetInputStateByte810(target_020c97d8) != 0) {
            self[0x45bc8] = 1;
            PlaySoundEffect(self + 0x462fc, 0x12f);
            SetSpriteAnimationIndex(self + 0x460e4, 8);
            switch (I32(self, 0x411fc)) {
            case 0:
            case 1:
                SetSpriteAnimationIndex(self + 0x45e04, 3);
                SetSpriteAnimationIndex(self + 0x46254, 10);
                break;
            case 2:
                SetSpriteAnimationIndex(self + 0x45e04, 4);
                SetSpriteAnimationIndex(self + 0x46254, 11);
                break;
            default:
                SetSpriteAnimationIndex(self + 0x45e04, 5);
                SetSpriteAnimationIndex(self + 0x46254, 12);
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
            LoadPaletteFromBuffer(SLOT(0x18), target_0221c9f0, 0);
            LoadSceneResourceMemory(target_021a0b70, 0x10, target_0221d488, 0, 1);
            LoadPaletteFromBuffer(SLOT(0x14), target_0221c9f0, 0);
            LoadPaletteFromBuffer(SLOT(0x24), target_0221c9f0, 0);
            LoadSceneBackgroundCharData(0x16, target_0221cb38, 0, 1);
            LoadTileResourceAt(target_021a0af8, 0, self + 0x42d40);
            LoadSceneBackgroundCharData(0x26, target_0221cf0c, 0, 1);
            LoadTileResourceAt(target_021a0b48, 0, self + 0x42d54);
            I32(self, 0x44760) = -1;
            I32(self, 0x44764) = -1;
            I32(self, 0x45bc4) = 1;
            SetControlVisibility(self + 0x45bcc, 1);
            SetControlVisibility(self + 0x45d3c, 1);
            SetControlVisibility(self + 0x45eac, 1);
            SetControlVisibility(self + 0x4601c, 1);
            SetControlVisibility(self + 0x4618c, 1);
            SetControlVisibility(self + 0x445d8, 0);
            SetControlVisibility(self + 0x431b8, 0);
            for (i = 0; i < 3; i++)
                SetControlVisibility(self + 0x42d68 + i * 0x170, 0);
            SetControlVisibility(self + 0x43608, 0);
            SetControlVisibility(self + 0x43778, 0);
            ApplySpriteIfEnabled(self + 0x411c8, 0x203);
        }
        break;
    case 1:
        if (frame >= 0x166) {
            int limit;
            if (++I32(self, 0x4475c) > 2)
                I32(self, 0x4475c) = 2;
            LoadPaletteFromBuffer(SLOT(0x18), target_021f04b8[I32(self, 0x4475c)], 0);
            LoadPaletteFromBuffer(SLOT(0x28), target_021f04b8[I32(self, 0x4475c)], 0);
            LoadSceneResourceMemory(target_021a0b70, 0x10, target_021f2df0, 0, 0);
            LoadPaletteFromBuffer(SLOT(0x14), target_021f18a0, 0);
            LoadPaletteFromBuffer(SLOT(0x24), target_021f18a0, 0);
            I32(self, 0x45bc4) = 2;
            SetControlVisibility(self + 0x45bcc, 0);
            SetControlVisibility(self + 0x45d3c, 0);
            SetControlVisibility(self + 0x45eac, 0);
            SetControlVisibility(self + 0x4601c, 0);
            SetControlVisibility(self + 0x4618c, 0);
            S16(self, 0x445ec) = 0;
            S16(self, 0x445ee) = 0;
            UpdateAnimationTimer(self + 0x445fc);
            StartWidgetMotionDefault(self + 0x445fc, 0, 0x12, 0xbc, 0x92, 0);
            StartWidgetMotionDefault(self + 0x445fc, 0x3d, 0x12, 0xbc, 0x92, 1);
            StartWidgetMotionDefault(self + 0x445fc, 0x4b, 0x12, 0x130, 0x92, 1);
            self[0x44604] &= ~2;
            SetControlVisibility(self + 0x445d8, 1);
            SetControlVisibility(self + 0x445d8, 1);
            SetControlVisibility(self + 0x431b8, 1);
            SetControlVisibility(self + 0x43608, 1);
            SetControlVisibility(self + 0x43778, 1);
            limit = I32(self, 0x411f8);
            if (limit > 999)
                limit = 999;
            UpdateResultsSpriteAnimation(self, limit);
            PlaySoundEffectAlt(self + 0x462fc, 0);
            ApplySpriteIfEnabled(self + 0x411c8, 0x204);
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
