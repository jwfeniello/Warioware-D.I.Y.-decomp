/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Setup ov026_021e9078_usa_Setup
#define AttachChildToVector_02010eb0 target_02010eb0
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneResourceFile target_0200b0d8
#define LoadTwoResources target_0200136c
#define UpdateSceneActorSprites_021ec074 target_021ec074
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MODE(t) F32(t, 0x43e54)
#define KIND(t) F32(t, 0x43e58)

struct Entry { u32 a; u16 *p; u32 c; };

extern "C" void LoadSceneResourceFile(void *, s32, const void *, s32, s32);
extern "C" void LoadTwoResources(void *);
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" void LoadSceneResourceDefault(void *, void *, s32);
extern "C" void UpdateSceneActorSprites_021ec074(void *);
extern "C" void AttachChildToVector_02010eb0(void *, void *);
struct Disp { u8 pad0[0x10]; s32 f10; u8 pad1[0x1c]; s32 f30; u8 pad2[0xf4]; };
extern "C" Disp target_020c94f4[2];
extern "C" const void *target_021ed268[];
extern "C" const void *target_021ed2b0[];
extern "C" u8 target_021a0b70[];
extern "C" u8 target_021eda88[];
extern "C" Entry target_021a0a6c[];
extern "C" u8 target_021eda94[];
extern "C" u8 target_021edaa0[];
extern "C" u8 target_021edaac[];

extern "C" void Setup(u8 *self)
{
    s32 i;
    Entry *e;

    target_020c94f4[0].f10 &= ~1;
    target_020c94f4[1].f10 &= ~1;
    target_020c94f4[0].f30 = 7;
    target_020c94f4[1].f30 = 7;
    LoadSceneResourceFile(target_021a0b70, 0x10, target_021ed268[MODE(self)], 0, 1);
    LoadSceneResourceFile(target_021a0b70, 0x20, target_021ed2b0[MODE(self)], 0, 1);
    LoadTwoResources(target_021eda88);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x14)], target_021eda94, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x24)], target_021eda94, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x18)], target_021edaa0, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x28)], target_021edaac, 0);
    e = &target_021a0a6c[GetSpriteShapeSizeIndex(0x14)];
    *e->p = 0;
    e = &target_021a0a6c[GetSpriteShapeSizeIndex(0x24)];
    *e->p = 0;
    UpdateSceneActorSprites_021ec074(self);
    AttachChildToVector_02010eb0(self + 0x2704, self + 0x43164);
    for (i = 0; i < 3; i++)
        AttachChildToVector_02010eb0(self + 0x2704, self + 0x425e4 + i * 0x170);
    for (i = 0; i < 4; i++)
        AttachChildToVector_02010eb0(self + 0x2704, self + 0x42a34 + i * 0x170);
    AttachChildToVector_02010eb0(self + 0x2704, self + 0x42ff4);
    for (i = 0; i < 2; i++)
        AttachChildToVector_02010eb0(self + 0x2704, self + 0x43724 + i * 0x170);
    for (i = 0; i < 2; i++)
        AttachChildToVector_02010eb0(self + 0x2704, self + 0x43444 + i * 0x170);
    AttachChildToVector_02010eb0(self + 0x2704, self + 0x43a04);
    if (KIND(self) != -1)
        AttachChildToVector_02010eb0(self + 0x2704, self + 0x43b74);
}
