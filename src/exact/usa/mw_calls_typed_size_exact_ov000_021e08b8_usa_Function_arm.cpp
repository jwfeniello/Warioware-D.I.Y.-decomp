/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneDisplayResources ov000_021e08b8_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define LoadTwoResources target_0200136c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadScreenGraphicsByIndex target_021e1d7c
#define LoadSceneCharResource target_0200aff0
#define SetSceneLayerParams target_02008ddc
#define LoadTileResourceAt target_02008fac
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetSpritePriority target_0200a90c
#define FreeSceneResources_021e0f54 target_021e0f54
#define InitializeScenePromptControls target_02035678
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadMessageBank target_0200c2e0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadScreenTilemap target_02009380
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define CopyTilesWithDefault target_01ff87cc
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define CheckFileExistsWhenIdle target_0200604c
#define Thunk_DestructOverlay11SceneDeleting_021e3430 target_021e3430
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;
struct Pt { u32 v[2]; };
extern "C" {
void FreeSceneResources_021e0f54(void *);
void InitializeScenePromptControls(void *);
void LoadTwoResources(void *);
u32 LoadFile(void *, int);
void NNS_G2dFontInitAuto(void *, u32);
void LoadMessageBank(void *, int);
void LoadCanvasCharFileWithFormat(void *, u32, int, int);
void LoadScreenTilemap(void *, u32, int, int);
u32 LoadAndRegisterPaletteFile(void *, void *, int);
u32 LoadAndRegisterTextureFile(void *, void *, int);
void DestructSceneBase(void *);
void ApplyDisplaySettings(void *);
int GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(void *, void *, int);
void LoadScreenGraphicsByIndex(void *, int, int);
void CopyTilesWithDefault(void *, int, int);
void LoadSceneCharResource(int, void *, int, int);
void ResetBackgroundLayers(void *);
void ReloadBackgroundPalettes(void *);
void SetSceneLayerParams(void *, int, int);
void LoadTileResourceAt(void *, int, void *);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, u32, u32, int);
void SetSpriteAnimParams(void *, u32, u32, int);
void SetSpriteAnimationIndex(void *, s16);
void SetWidgetSpritePriority(void *);
void AttachChildToVector_02010eb0(void *, void *);
void SetControlVisibility(void *, int);
void CheckFileExistsWhenIdle(void *, int);
extern u8 target_021e3408[], target_021e3410[], target_021a2760[], target_021e3424[];
extern u32 target_021e2fec[], target_021e3158[];
extern u8 Thunk_DestructOverlay11SceneDeleting_021e3430[], target_021e3438[], SceneThunk_CallMember38Virtual08_021e3440[], target_021e344c[];
extern u8 target_020c94f4[], target_021a0a6c[], target_021e3458[], target_021e3464[];
extern u8 target_021a0ad0[], target_021a0b20[], target_021e2a20[], target_021e2110[], target_021e1ea8[], target_020ca010[];
}
struct E28 { u8 b[0x28]; };
struct E14 { u8 b[0x14]; };
struct Obj { u8 pad0[0x14]; s16 x; s16 y; u8 pad18[0xc8 - 0x18]; u8 sub[0xdf - 0xc8]; u8 bits; u8 pade0[0x164 - 0xe0]; u16 mode; u8 pad166[0x16c - 0x166]; u16 h; u8 pad16e[2]; };
struct Sm { u8 pad0[0x14]; s16 x; s16 y; u8 rest[0xdc - 0x18]; };
struct W91a0 { u8 pad0[0x14]; u16 a; u16 b; u8 pad18[2]; u16 c; u16 d; u8 pad1e[0x58 - 0x1e]; u32 p; u8 pad5c[0x6c - 0x5c]; Pt pos; u8 pad74[0xc8 - 0x74]; };
struct W9268 { u8 pad0[0x21]; u8 bits; u8 pad22[0x58 - 0x22]; u32 p; u8 pad5c[0xc8 - 0x5c]; };
struct B0 { u8 b0[0x38]; };
struct LB { u8 list[0x24c8 - 0x38]; };
struct Big : B0, LB {
  u32 r24c8;
  u32 r24cc;
  u32 r24d0;
  u32 r24d4;
  u32 r24d8;
  u32 r24dc;
  u32 r24e0;
  u32 r24e4;
  E28 e28[0x19];
  E14 e14[0x27];
  u32 r2bdc;
  u8 o2be0[8];
  u8 o2be8[0xd8];
  Obj objs[0x24];
  u8 o6080[0xd8];
  Obj ents[0x20];
  u8 o8f58[0xd8];
  Obj o9030;
  W91a0 w;
  W9268 v;
  u8 pad9330[0x9644 - 0x9330];
  Sm o9644;
  Sm o9720;
  u8 pad97fc[0x9800 - 0x97fc];
  u32 r9800;
  u8 pad9804[0x9810 - 0x9804];
  u32 r9810;
};
#define G(o) (*(u32 *)(target_020c94f4 + (o)))
#define SETMODE(n, v) S->objs[n].mode = (u16)((S->objs[n].mode & ~0xc00) | (v))

extern "C" void InitSceneDisplayResources(Big *S)
{
    FreeSceneResources_021e0f54(S);
    InitializeScenePromptControls(S);
    LoadTwoResources(target_021e3408);
    S->r2bdc = LoadFile(target_021e3410, 0);
    NNS_G2dFontInitAuto(S->o2be0, S->r2bdc);
    LoadMessageBank(target_021a2760, 0x3c);
    LoadTwoResources(target_021e3424);
    for (int i = 0; i < 0x19; i++) LoadCanvasCharFileWithFormat(&S->e28[i], target_021e2fec[i], 0, 1);
    for (int i = 0; i < 0x27; i++) LoadScreenTilemap(&S->e14[i], target_021e3158[i], 0, 0);
    S->r24c8 = LoadAndRegisterPaletteFile(&S->r24d0, Thunk_DestructOverlay11SceneDeleting_021e3430, 0);
    S->r24cc = LoadAndRegisterTextureFile(&S->r24d4, target_021e3438, 0);
    S->r24d8 = LoadAndRegisterPaletteFile(&S->r24e0, SceneThunk_CallMember38Virtual08_021e3440, 0);
    S->r24dc = LoadAndRegisterTextureFile(&S->r24e4, target_021e344c, 0);
    DestructSceneBase(target_020c94f4);
    G(0x130) = 0; G(0x138) = 0x11; G(0x194) = 0; G(0x190) = 2; G(0x198) = 2; G(0x18c) = 3;
    G(0x13c) = 2; G(0x14c) = 0; G(0x15c) = 0; G(0x178) = 1; G(0x148) = 1; G(0x158) = 5;
    G(0x170) = 3; G(0x188) = 7; G(4) = 0; G(0x10) = 0x11; G(0x68) = 2; G(0x70) = 1;
    G(0x6c) = 2; G(0x64) = 3; G(0x14) = 2; G(0x24) = 0; G(0x34) = 0; G(0x4c) = 0;
    G(0x20) = 1; G(0x30) = 6; G(0x48) = 3; G(0x60) = 5;
    ApplyDisplaySettings(target_020c94f4);
    LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x18) * 0xc, target_021e3458, 0);
    LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x28) * 0xc, target_021e3458, 0);
    LoadScreenGraphicsByIndex(S, 0x14, 0);
    LoadScreenGraphicsByIndex(S, 0x24, 0);
    CopyTilesWithDefault(S->e28, 0x34, 0);
    LoadSceneCharResource(0x10, target_021e3464, 0, 1);
    LoadSceneCharResource(0x20, target_021e3464, 0, 1);
    ResetBackgroundLayers(target_021a0ad0);
    ReloadBackgroundPalettes(target_021a0ad0);
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x10] = 1;
    SetSceneLayerParams(target_021a0b20, 2, 0);
    SetSceneLayerParams(target_021a0ad0, 2, 0);
    LoadTileResourceAt(target_021a0b20, 0, &S->e14[0]);
    LoadTileResourceAt(target_021a0ad0, 0, &S->e14[1]);
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x24] = 1;
    S->w.p = (u32)(static_cast<LB *>(S));
    S->w.a = 0x80; S->w.b = 0x60; S->w.c = 0x80; S->w.d = 0x60;
    Pt pt;
    pt.v[0] = *(u32 *)(target_021e2a20 + 8);
    pt.v[1] = *(u32 *)(target_021e2a20 + 0xc) - 0x70;
    S->w.pos = pt;
    AttachSpriteWidgetToVector(S->o2be8, S->objs, target_021e2110, 0x24, static_cast<LB *>(S), S->r24d0, S->r24d4, 0);
    for (int i = 0; i < 0x20; i++) {
        Obj *sb = &S->ents[i];
        SetSpriteAnimParams(&S->ents[i], S->r24d0, S->r24d4, 0);
        SetSpriteAnimationIndex(sb->sub, (s16)(i % 9 + 3));
        S->ents[i].h = 0x18;
        S->ents[i].x = -0x20;
        S->ents[i].y = -0x20;
        sb->bits = (sb->bits & ~1) | 1;
        SetWidgetSpritePriority(sb->sub);
        AttachChildToVector_02010eb0(S->o6080, sb);
    }
    AttachSpriteWidgetToVector(S->o8f58, &S->o9030, target_021e1ea8, 1, static_cast<LB *>(S), S->r24e0, S->r24e4, 0);
    AttachChildToVector_02010eb0(S->list, S->o2be8);
    AttachChildToVector_02010eb0(S->list, S->o6080);
    AttachChildToVector_02010eb0(S->list, S->o8f58);
    AttachChildToVector_02010eb0(S->list, &S->w);
    AttachChildToVector_02010eb0(S->list, &S->o9644);
    AttachChildToVector_02010eb0(S->list, &S->o9720);
    AttachChildToVector_02010eb0(S->list, &S->v);
    for (int i = 0; i < 0x24; i++) SetControlVisibility(&S->objs[i], 0);
    SetControlVisibility(S->o6080, 0);
    SetControlVisibility(S->o8f58, 0);
    SETMODE(0, 0xc00);
    SETMODE(29, 0x800);
    SETMODE(27, 0x800);
    SETMODE(30, 0x800);
    SETMODE(31, 0x800);
    SETMODE(32, 0x800);
    S->o9030.bits = (S->o9030.bits & ~1) | 1;
    SetWidgetSpritePriority(S->o9030.sub);
    S->o9644.x = 0x80; S->o9644.y = 0xb4;
    SetControlVisibility(&S->o9644, 0);
    S->o9720.x = 0x80; S->o9720.y = 0xa0;
    SetControlVisibility(&S->o9720, 0);
    S->v.p = (u32)(static_cast<LB *>(S));
    S->v.bits = (S->v.bits & ~1) | 1;
    S->r9800 = 0;
    S->r9810 = 0;
    CheckFileExistsWhenIdle(target_020ca010, 0x3d);
}
