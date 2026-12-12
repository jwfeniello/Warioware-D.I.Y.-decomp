/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneResourcesAndSounds ov026_021eb154_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimationIndex target_0200aa2c
#define ApplySpriteIfEnabled target_02005b84
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define SetControlVisibility target_0200ea20
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define IsSceneEnabled target_02039dbc
#define LoadTwoResources target_0200136c
#define UpdateSceneActorSprites_021ec074 target_021ec074
#define ShowSceneActorsAndBackgrounds target_021ebcac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MODE(t) (((s32 *)(t))[0x43e54/4])
#define KIND(t) F32(t, 0x43e58)

struct Entry { u32 a; u16 *p; u32 c; };

extern "C" void PlaySoundEffectAlt(void *, s32);
extern "C" void ApplySpriteIfEnabled(void *, s32);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" s32 IsSceneEnabled(void);
extern "C" void LoadTwoResources(void *);
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" void LoadSceneResourceDefault(void *, void *, s32);
extern "C" void UpdateSceneActorSprites_021ec074(void *);
extern "C" void AttachChildToVector_02010eb0(void *, void *);
extern "C" void ShowSceneActorsAndBackgrounds(void *);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" u8 target_021eda88[];
extern "C" Entry target_021a0a6c[];
extern "C" u8 target_021eda94[];
extern "C" u8 target_021edaa0[];
extern "C" u8 target_021edaac[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec994[];
extern "C" s16 target_021eca0c[];
extern "C" s16 target_021ec940[];
extern "C" s16 target_021ec910[];

extern "C" void InitSceneResourcesAndSounds(u8 *self)
{
    s32 j, i;

    PlaySoundEffectAlt(self + 0x411c8, 0x10);
    if (IsSceneEnabled() != 0) {
        switch (KIND(self)) {
        case 2: ApplySpriteIfEnabled(self + 0x411c8, 0x1c8); break;
        case 0: ApplySpriteIfEnabled(self + 0x411c8, 0x1d0); break;
        case 1: ApplySpriteIfEnabled(self + 0x411c8, 0x1d8); break;
        default: ApplySpriteIfEnabled(self + 0x411c8, 0x1c8); break;
        }
        PlaySoundEffect(self + 0x425dc, 0x115);
    }
    LoadTwoResources(target_021eda88);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x14)], target_021eda94, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x24)], target_021eda94, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x18)], target_021edaa0, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x28)], target_021edaac, 0);
    UpdateSceneActorSprites_021ec074(self);
    AttachChildToVector_02010eb0(self + 0x262c, self + 0x43164);
    for (i = 0; i < 3; i++)
        AttachChildToVector_02010eb0(self + 0x262c, self + 0x425e4 + i * 0x170);
    for (i = 0; i < 4; i++)
        AttachChildToVector_02010eb0(self + 0x262c, self + 0x42a34 + i * 0x170);
    AttachChildToVector_02010eb0(self + 0x262c, self + 0x42ff4);
    for (i = 0; i < 2; i++)
        AttachChildToVector_02010eb0(self + 0x262c, self + 0x43724 + i * 0x170);
    for (i = 0; i < 2; i++)
        AttachChildToVector_02010eb0(self + 0x262c, self + 0x43444 + i * 0x170);
    AttachChildToVector_02010eb0(self + 0x262c, self + 0x43a04);
    ShowSceneActorsAndBackgrounds(self);
    for (i = 0; i < 3; i++)
        SetControlVisibility(self + 0x425e4 + i * 0x170, 0);
    for (j = 0; j < 4; j++) {
        u8 *p = self + 0x42a34 + j * 0x170;
        SetSpriteAnimationIndex(p + 0xc8, target_021ec9dc[MODE(self)]);
        SetControlVisibility(p, 0);
    }
    SetSpriteAnimationIndex(self + 0x430bc, target_021ec994[MODE(self)]);
    SetSpriteAnimationIndex(self + 0x437ec, (s16)(target_021eca0c[MODE(self)] + 5));
    SetSpriteAnimationIndex(self + 0x4395c, (s16)(target_021eca0c[MODE(self)] + 5));
    SetSpriteAnimationIndex(self + 0x4350c, target_021ec940[MODE(self)]);
    SetSpriteAnimationIndex(self + 0x4367c, target_021ec910[MODE(self)]);
}
