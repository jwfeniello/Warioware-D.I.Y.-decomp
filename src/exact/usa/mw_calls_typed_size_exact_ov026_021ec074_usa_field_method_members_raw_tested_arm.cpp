/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneActorSprites_021ec074 ov026_021ec074_usa_field_method_members_raw
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define SetWidgetSpritePriority target_0200a90c
#define ConfigureMenuMusicTrack target_021eca48
#define SetSpritePosition_021eb9c4 target_021eb9c4
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Anim {
    u8 pad[0x16];
    u8 priority;
    u8 visible : 1;
    u8 hflip : 1;
    u8 rest : 6;
};
struct Sprite {
    u8 head[0x14];
    s16 x, y;
    u8 pad18[0xc8 - 0x18];
    Anim anim;
    u8 pad[0x164 - 0xc8 - sizeof(Anim)];
    u16 lo : 10;
    u16 mode : 2;
    u16 hi : 4;
    u8 pad166[6];
    s16 depth;
    u8 pad16e[2];
};
struct Scene {
    u8 pad[0x422f4];
    s32 smallA, smallB;
    u8 pad2[8];
    s32 largeA, largeB;
    u8 pad3[0x425e4 - 0x4230c];
    Sprite arrows[3];
    Sprite buttons[4];
    Sprite title;
    Sprite banner;
    Sprite unused;
    Sprite pagers[2];
    Sprite pages[2];
    Sprite back;
    Sprite badge;
    Sprite extra;
    s32 kind;
    s32 badgeKind;
};

extern "C" {
extern s16 target_021ec928[];
extern s16 target_021ec9a0[];
extern s16 target_021ec9dc[];
extern s16 target_021ec9e8[];
extern s16 target_021ec9f4[];
extern s16 target_021eca0c[];
extern s16 target_021eca24[];
extern s16 target_021eca30[];
extern s16 ConfigureMenuMusicTrack[];
extern s32 target_021a2c38;
extern s32 target_021a2c78;
void SetSpritePosition_021eb9c4(Sprite *, s16, s16);
void SetWidgetSpritePriority(Anim *);
void SetSpriteAnimationIndex(Anim *, s16);
void SetControlVisibility(Sprite *, int);
void SetSpriteAnimParams(Sprite *, s32, s32, int);
}

extern "C" void UpdateSceneActorSprites_021ec074(Scene *self) {

    for (int i = 0; i < 3; i++) {
        SetSpriteAnimParams(&self->arrows[i], self->largeA, self->largeB, 0);
        self->arrows[i].depth = 0x28;
        Sprite *s = &self->arrows[i];
        SetSpriteAnimationIndex(&s->anim, target_021eca24[self->kind]);
        int step = target_021eca30[self->kind];
        SetSpritePosition_021eb9c4(s, (s16)(step * (i - 1) + 0x80), target_021ec928[self->kind]);
    }
    for (int i = 0; i < 4; i++) {
        Sprite *s = &self->buttons[i];
        SetSpriteAnimParams(s, self->largeA, self->largeB, 0);
        self->buttons[i].depth = 0x28;
        self->buttons[i].x = i * 0x3d + 0x24;
        self->buttons[i].y = 0xab;
        SetSpriteAnimationIndex(&s->anim, target_021ec9dc[self->kind]);
    }
    SetSpriteAnimParams(&self->title, self->largeA, self->largeB, 0);
    self->title.depth = 0x28;
    SetSpriteAnimationIndex(&self->title.anim, target_021ec9e8[self->kind]);
    self->title.x = 0x80;
    self->title.y = 0x9e;
    self->title.anim.visible = 1;
    self->title.anim.hflip = 0;
    SetWidgetSpritePriority(&self->title.anim);
    for (int i = 0; i < 2; i++) {
        SetSpriteAnimParams(&self->pages[i], self->smallA, self->smallB, 0);
        self->pages[i].depth = 0x18;
        Sprite *s = &self->pages[i];
        s->anim.visible = 1;
        s->anim.hflip = 0;
        SetWidgetSpritePriority(&s->anim);
        s->anim.priority = 0xf;
    }
    SetSpriteAnimationIndex(&self->pages[0].anim, target_021eca0c[self->kind]);
    self->pages[0].x = 8;
    self->pages[0].y = 0x5c;
    SetSpriteAnimationIndex(&self->pages[1].anim, target_021eca0c[self->kind]);
    self->pages[1].x = 0xf8;
    self->pages[1].y = 0x5c;
    for (int i = 0; i < 2; i++) {
        SetSpriteAnimParams(&self->pagers[i], self->smallA, self->smallB, 0);
        self->pagers[i].depth = 0x18;
        Sprite *s = &self->pagers[i];
        s->anim.visible = 1;
        s->anim.hflip = 0;
        SetWidgetSpritePriority(&s->anim);
    }
    SetSpriteAnimationIndex(&self->pagers[0].anim, target_021ec9a0[self->kind]);
    self->pagers[0].x = 0x78;
    self->pagers[0].y = 0xa3;
    SetSpriteAnimationIndex(&self->pagers[1].anim, target_021ec9a0[self->kind]);
    self->pagers[1].x = 0x88;
    self->pagers[1].y = 0xa3;
    SetSpriteAnimParams(&self->back, self->smallA, self->smallB, 0);
    self->back.depth = 0x18;
    SetSpriteAnimationIndex(&self->back.anim, target_021ec9f4[self->kind]);
    self->back.mode = 1;
    SetControlVisibility(&self->back, 0);
    SetSpriteAnimParams(&self->banner, self->largeA, self->largeB, 0);
    self->banner.depth = 0x28;
    SetSpriteAnimationIndex(&self->banner.anim, ConfigureMenuMusicTrack[self->kind]);
    self->banner.mode = 0;
    self->banner.x = 0x80;
    self->banner.y = 0x50;
    SetControlVisibility(&self->banner, 0);
    if (self->badgeKind != -1) {
        SetSpriteAnimParams(&self->badge, self->smallA, self->smallB, 0);
        self->badge.depth = 0x18;
        switch (self->badgeKind) {
        case 0:
        case 1:
            SetSpriteAnimationIndex(&self->badge.anim, (s16)self->badgeKind);
            break;
        case 2:
            switch (target_021a2c78) {
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                SetSpriteAnimationIndex(&self->badge.anim, (s16)(target_021a2c78 - 7));
                break;
            default:
                SetSpriteAnimationIndex(&self->badge.anim, 7);
                break;
            }
            break;
        }
        self->badge.x = 0x80;
        self->badge.y = 0x10;
        SetControlVisibility(&self->badge, 0);
    }
    if (target_021a2c38 == 7) {
        SetSpriteAnimParams(&self->extra, self->largeA, self->largeB, 0);
        self->extra.depth = 0x28;
        SetSpriteAnimationIndex(&self->extra.anim, 0x1d);
        self->extra.mode = 0;
        self->extra.x = 0xf4;
        self->extra.y = 0xc;
        SetControlVisibility(&self->extra, 1);
    }
}
