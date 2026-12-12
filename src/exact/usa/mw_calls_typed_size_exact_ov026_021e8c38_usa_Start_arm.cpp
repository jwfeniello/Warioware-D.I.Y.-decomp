/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define ApplySpriteIfEnabled target_02005b84
#define IsSceneEnabled target_02039dbc
#define PlaySoundEffect target_02005ba4
#define ShowSceneActorsAndBackgrounds target_021ebcac
#define SetGraphicsEditorControlsFlag target_021ec958
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct Elem {
    u8 head[0xc8];
    u8 label[0x170 - 0xc8];
};

class Start {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void Refresh();
    u8 pad[0x43e54 - 4];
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

extern "C" s32 IsSceneEnabled(void);
extern "C" void ApplySpriteIfEnabled(void *, s32);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void ShowSceneActorsAndBackgrounds(void *);
extern "C" s16 target_021ec9e8[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021eca0c[];
extern "C" s16 SetGraphicsEditorControlsFlag[];
extern "C" s16 target_021ec9a0[];
extern "C" s32 target_021a2c44;
extern "C" Flags target_020c94f4;

#define AT(o) ((u8 *)self + (o))

extern "C" void ov026_021e8c38_usa_Start(Start *self)
{
    if (self->busy != 0)
        return;
    if (IsSceneEnabled() != 0) {
        switch (self->kind) {
        case 2: ApplySpriteIfEnabled(AT(0x411c8), 0x1c8); break;
        case 0: ApplySpriteIfEnabled(AT(0x411c8), 0x1d0); break;
        case 1: ApplySpriteIfEnabled(AT(0x411c8), 0x1d8); break;
        default: ApplySpriteIfEnabled(AT(0x411c8), 0x1c8); break;
        }
        PlaySoundEffect(AT(0x425dc), 0x115);
    }
    self->Refresh();
    SetSpriteAnimationIndex(AT(0x430bc), target_021ec9e8[self->mode]);
    for (s32 i = 0; i < target_021a2c44; i++) {
        if (self->tagged != 0)
            SetControlVisibility(&((Elem *)AT(0x42a34))[i], 1);
        SetSpriteAnimationIndex(((Elem *)AT(0x42a34))[i].label, target_021ec9dc[self->mode]);
    }
    for (s32 j = 0; j < 3; j++)
        SetControlVisibility(&((Elem *)AT(0x425e4))[j], 0);
    if (self->kind != -1)
        SetControlVisibility(AT(0x43b74), 0);
    for (s32 k = 0; k < 2; k++) {
        Elem *p = &((Elem *)AT(0x43724))[k];
        SetSpriteAnimationIndex(p->label, target_021eca0c[self->mode]);
        SetControlVisibility(p, 1);
    }
    SetSpriteAnimationIndex(AT(0x4350c), SetGraphicsEditorControlsFlag[self->mode]);
    SetControlVisibility(AT(0x43444), 1);
    SetSpriteAnimationIndex(AT(0x4367c), target_021ec9a0[self->mode]);
    SetControlVisibility(AT(0x435b4), 1);
    ShowSceneActorsAndBackgrounds(self);
    target_020c94f4.a |= 4;
    target_020c94f4.b |= 4;
}
