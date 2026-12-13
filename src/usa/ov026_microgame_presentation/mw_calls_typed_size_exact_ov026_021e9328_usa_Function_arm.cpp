/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneActorSprites_021e9328 ov026_021e9328_usa_Function
#define SetControlVisibility target_0200ea20
#define SetFrameTimeFixed target_021ec7dc
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define IsSceneEnabled target_02039dbc
#define ShowSceneActorsAndBackgrounds target_021ebcac
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MODE(t) (((s32 *)(t))[0x43e54 / 4])
#define KIND(t) F32(t, 0x43e58)

extern "C" void SetFrameTimeFixed(void *, void *);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void PlaySoundEffectAlt(void *, s32);
extern "C" void PlaySoundIfEnabled(void *, s32);
extern "C" s32 IsSceneEnabled(void);
extern "C" void ShowSceneActorsAndBackgrounds(void *);
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec988[];
extern "C" s16 target_021ec934[];
extern "C" s16 target_021eca00[];
extern "C" s16 target_021eca0c[];
struct G94 { u8 pad[0x10]; s32 flags; };
extern "C" G94 gScreens;

struct W { u8 head[0xc8]; u8 image[0xa8]; };
extern "C" void UpdateSceneActorSprites_021e9328(u8 *self)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *p = self + 0x42a34 + i * 0x170;
        SetFrameTimeFixed(self, p + 0xc8);
        SetControlVisibility(p, 0);
    }
    for (i = 0; i < F32(self, 0x411f4); i++) {
        if (F8(self, 0x43e66) != 0)
            SetControlVisibility(((W *)(self + 0x42a34))[i].head, 1);
        SetSpriteAnimationIndex(((W *)(self + 0x42a34))[i].image, (s16)(target_021ec9dc[MODE(self)] + 2));
    }
    SetSpriteAnimationIndex(self + 0x430bc, target_021ec988[MODE(self)]);
    SetControlVisibility(self + 0x42ff4, 1);
    SetFrameTimeFixed(self, self + 0x430bc);
    SetSpriteAnimationIndex(self + 0x4350c, target_021ec934[MODE(self)]);
    SetControlVisibility(self + 0x43444, 1);
    SetFrameTimeFixed(self, self + 0x4350c);
    SetSpriteAnimationIndex(self + 0x4367c, target_021eca00[MODE(self)]);
    SetControlVisibility(self + 0x435b4, 1);
    SetFrameTimeFixed(self, self + 0x4367c);
    for (s32 k = 0; k < 2; k++) {
        W *p = &((W *)(self + 0x43724))[k];
        SetSpriteAnimationIndex(p->image, (s16)(target_021eca0c[MODE(self)] + 3));
        SetControlVisibility(p->head, 1);
        SetFrameTimeFixed(self, p->image);
    }
    PlaySoundEffectAlt(self + 0x411c8, 1);
    if (IsSceneEnabled() != 0) {
        switch (KIND(self)) {
        case 2: PlaySoundIfEnabled(self + 0x411c8, 0x1c9); break;
        case 0: PlaySoundIfEnabled(self + 0x411c8, 0x1d1); break;
        case 1: PlaySoundIfEnabled(self + 0x411c8, 0x1d9); break;
        default: PlaySoundIfEnabled(self + 0x411c8, 0x1c9); break;
        }
    }
    ShowSceneActorsAndBackgrounds(self);
    gScreens.flags |= 2;
    PlaySoundEffectAlt(self + 0x425dc, 0);
}
