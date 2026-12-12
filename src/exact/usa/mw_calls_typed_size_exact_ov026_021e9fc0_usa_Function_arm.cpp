/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneActorsWithBackgroundLoad ov026_021e9fc0_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetFrameTimeFixed target_021ec7dc
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ShowSceneActorsAndBackgrounds target_021ebcac
#define LoadTwoResources target_0200136c
#define IsSceneVariantSoundEnabled target_021e428c
#define SetGraphicsEditorControlsFlag target_021ec958
/* NAMES END */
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

extern "C" void LoadTwoResources(void *);
extern "C" u8 target_021eda88[];
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" void LoadSceneResourceDefault(void *, void *, s32);
extern "C" s32 IsSceneVariantSoundEnabled(void *);
extern "C" void SetFrameTimeFixed(void *, void *);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void ShowSceneActorsAndBackgrounds(void *);
extern "C" Entry target_021a0a6c[];
extern "C" u8 target_021eda94[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec988[];
extern "C" s16 target_021ec934[];
extern "C" s16 target_021eca00[];
extern "C" s16 target_021eca0c[];
extern "C" s16 target_021ec9e8[];
extern "C" s16 SetGraphicsEditorControlsFlag[];
extern "C" s16 target_021ec9a0[];
extern "C" Regs target_020c94f4;

extern "C" void InitSceneActorsWithBackgroundLoad(Self *self)
{
    s32 i;

    target_020c94f4.f10 &= ~1;
    target_020c94f4.f138 &= ~1;
    target_020c94f4.f10 |= 2;
    LoadTwoResources(target_021eda88);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x14)], target_021eda94, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x24)], target_021eda94, 0);
    if (IsSceneVariantSoundEnabled(self) == 0) {
        for (i = 0; i < 4; i++) {
            Obj *o = &self->objs[i];
            SetFrameTimeFixed(self, o->anim);
            SetControlVisibility(o->spr, 0);
        }
        for (i = 0; i < self->count; i++) {
            if (self->flag != 0)
                SetControlVisibility(self->objs[i].spr, 1);
            SetSpriteAnimationIndex((u8 *)&self->objs[i] + 0xc8, (s16)(target_021ec9dc[self->mode] + 2));
        }
        SetSpriteAnimationIndex(self->objs[4].anim, target_021ec988[self->mode]);
        SetControlVisibility(self->objs[4].spr, 1);
        SetFrameTimeFixed(self, self->objs[4].anim);
        SetSpriteAnimationIndex(self->objs[7].anim, target_021ec934[self->mode]);
        SetControlVisibility(self->objs[7].spr, 1);
        SetFrameTimeFixed(self, self->objs[7].anim);
        SetSpriteAnimationIndex(self->objs[8].anim, target_021eca00[self->mode]);
        SetControlVisibility(self->objs[8].spr, 1);
        SetFrameTimeFixed(self, self->objs[8].anim);
        for (int j = 0; j < 2; j++) {
            Obj *o = &self->pair[j];
            SetSpriteAnimationIndex(o->anim, (s16)(target_021eca0c[self->mode] + 3));
            SetControlVisibility(o->spr, 1);
            SetFrameTimeFixed(self, o->anim);
        }
        ShowSceneActorsAndBackgrounds(self);
        target_020c94f4.f10 |= 2;
    } else {
        for (i = 0; i < 4; i++) {
            if (self->flag != 0)
                SetControlVisibility(self->objs[i].spr, i < self->count + 1 ? 1 : 0);
            SetSpriteAnimationIndex((u8 *)&self->objs[i] + 0xc8, target_021ec9dc[self->mode]);
        }
        SetSpriteAnimationIndex(self->objs[4].anim, target_021ec9e8[self->mode]);
        SetSpriteAnimationIndex(self->objs[7].anim, SetGraphicsEditorControlsFlag[self->mode]);
        SetSpriteAnimationIndex(self->objs[8].anim, target_021ec9a0[self->mode]);
        for (i = 0; i < 2; i++)
            SetSpriteAnimationIndex((u8 *)&self->pair[i] + 0xc8, target_021eca0c[self->mode]);
        ShowSceneActorsAndBackgrounds(self);
    }
}
