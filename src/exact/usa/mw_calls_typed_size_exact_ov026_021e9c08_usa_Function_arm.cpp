/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneActors ov026_021e9c08_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetFrameTimeFixed target_021ec7dc
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ShowSceneActorsAndBackgrounds target_021ebcac
#define IsSceneVariantSoundEnabled target_021e428c
#define SetGraphicsEditorControlsFlag target_021ec958
/* NAMES END */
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
extern "C" Flags target_020c94f4;

#define AT(o) ((u8 *)self + (o))
#define ELEM(o, i) (&((Elem *)AT(o))[i])

extern "C" void InitSceneActors(Scene *self)
{
    target_020c94f4.a &= ~1;
    target_020c94f4.b &= ~1;
    target_020c94f4.a |= 2;
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x14)], target_021eda94, 0);
    LoadSceneResourceDefault(&target_021a0a6c[GetSpriteShapeSizeIndex(0x24)], target_021eda94, 0);
    if (IsSceneVariantSoundEnabled(self) == 0) {
        for (s32 i = 0; i < 4; i++) {
            Elem *p = &self->players[i];
            SetFrameTimeFixed(self, p->label);
            SetControlVisibility(p, 0);
        }
        for (s32 j = 0; j < self->count; j++) {
            if (self->tagged != 0)
                SetControlVisibility(&self->players[j], 1);
            SetSpriteAnimationIndex(ELEM(0x42a34, j)->label, (s16)(target_021ec9dc[self->mode] + 2));
        }
        SetSpriteAnimationIndex(self->e7.label, target_021ec988[self->mode]);
        SetControlVisibility(&self->e7, 1);
        SetFrameTimeFixed(self, self->e7.label);
        SetSpriteAnimationIndex(self->e10.label, target_021ec934[self->mode]);
        SetControlVisibility(&self->e10, 1);
        SetFrameTimeFixed(self, self->e10.label);
        SetSpriteAnimationIndex(self->e11.label, target_021eca00[self->mode]);
        SetControlVisibility(&self->e11, 1);
        SetFrameTimeFixed(self, self->e11.label);
        for (s32 k = 0; k < 2; k++) {
            Elem *p = &self->pair[k];
            SetSpriteAnimationIndex(p->label, (s16)(target_021eca0c[self->mode] + 3));
            SetControlVisibility(p, 1);
            SetFrameTimeFixed(self, p->label);
        }
        ShowSceneActorsAndBackgrounds(self);
        target_020c94f4.a |= 2;
    } else {
        for (s32 i = 0; i < 4; i++) {
            if (self->tagged != 0)
                SetControlVisibility(&self->players[i], i < self->count ? 1 : 0);
            SetSpriteAnimationIndex(ELEM(0x42a34, i)->label, target_021ec9dc[self->mode]);
        }
        SetSpriteAnimationIndex(self->e7.label, target_021ec9e8[self->mode]);
        SetSpriteAnimationIndex(self->e10.label, SetGraphicsEditorControlsFlag[self->mode]);
        SetSpriteAnimationIndex(self->e11.label, target_021ec9a0[self->mode]);
        for (s32 k = 0; k < 2; k++)
            SetSpriteAnimationIndex(ELEM(0x43724, k)->label, target_021eca0c[self->mode]);
        ShowSceneActorsAndBackgrounds(self);
    }
}
