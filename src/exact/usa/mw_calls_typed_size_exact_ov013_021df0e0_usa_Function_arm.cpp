/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPreviewSceneDisplay ov013_021df0e0_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define LoadBgPaletteSlot target_020085c0
#define SetSpriteAnimationIndex target_0200aa2c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetEntryAnimation target_02011960
#define LoadMessageBank target_0200c2e0
#define LoadTwoResources target_0200136c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define SetSpriteAnimParams target_020118bc
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ReleaseSceneResources_021dffd4 target_021dffd4
#define InitializeScenePromptControls target_02035678
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define SetSceneLayerParams target_02008ddc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadCanvasCharFileWithFormat target_01ff8540
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetHandler target_02011dbc
#define CheckScriptSceneReady target_02046d6c
#define InitSceneScriptControls target_02039d9c
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define GetMessageString target_0200c3cc
#define InitSceneMessageWindow target_02038de4
#define SelectNodeEntry target_02011cc8
#define AreAllSoundPatternsActive target_021e2044
#define DrawGlyphToImageBuffer target_02039a64
#define IsSoundPatternInactive_021dff98 target_021dff98
#define StartSlideInFromLeft target_0200f3b4
#define DrawSceneEditTextLabels_021e1df0 target_021e1df0
#define UpdatePreviewTempoAnimation target_021e1f64
#define SetPreviewPlaybackTimedAnimation target_021e1e60
#define ShowPreviewEntryAnimations target_021e1684
#define InitTempoTiming target_020346e8
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define StartScreenFadeOnce target_02005f30
#define ShowControlWithParams target_02012198
#define StartTransferTransitionPrompt target_021e4224
#define Thunk_InitScene_021e3460 target_021e3460
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void ReleaseSceneResources_021dffd4(u8 *self);
void InitializeScenePromptControls(u8 *self);
void LoadMessageBank(void *a, int b);
void DestructSceneBase(void *a);
void ApplyDisplaySettings(void *a);
void LoadTwoResources(void *a);
int GetSpriteShapeSizeIndex(int a);
void LoadSceneResourceDefault(void *a, void *b, int c);
void LoadCharacterGraphicsFile(int a, void *b, int c, int d);
void LoadSceneCharResource(int a, void *b, int c, int d);
void ResetBackgroundLayers(void *a);
void SetSceneLayerParams(void *a, int b, int c);
void FillTilemapRange(void *a, int b);
void LoadScreenTilemap(void *a, void *b, int c, int d);
int LoadAndRegisterPaletteFile(void *a, void *b, int c);
int LoadAndRegisterTextureFile(void *a, void *b, int c);
void LoadCanvasCharFileWithFormat(void *a, void *b, int c, int d);
void LoadBgPaletteSlot(int a, int b);
void AttachSpriteWidgetWithCallbacks(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
void AttachSpriteWidgetToVector(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
struct Vec2 { int x, y; };
void SetWidgetHandler(void *a, void *b, Vec2 v);
int AttachChildToVector_02010eb0(void *a, void *b);
int CheckScriptSceneReady(void *a);
void InitSceneScriptControls(u8 *self);
void HideControlAndRefresh(void *a);
void SetSpriteAnimParams(void *a, int b, int c, int d);
void SetControlVisibility(void *a, int b);
void InitSceneScriptSpriteControl(void *a, int b, int c, int d, int e);
int GetMessageString(void *a, int b);
void InitSceneMessageWindow(u8 *self, int b);
void SelectNodeEntry(void *a, int b);
int AreAllSoundPatternsActive(u8 *self);
void SetSpriteAnimationIndex(void *a, int b);
int DrawGlyphToImageBuffer(u8 *self, void *b, void *c, int d);
int IsSoundPatternInactive_021dff98(void *a, int b);
void SetEntryAnimation(void *a, int b, int c);
void StartSlideInFromLeft(void *a, int b, int c, void *d, Vec2 v);
void DrawSceneEditTextLabels_021e1df0(u8 *self);
void UpdatePreviewTempoAnimation(u8 *self);
void SetPreviewPlaybackTimedAnimation(u8 *self);
void ShowPreviewEntryAnimations(u8 *self);
void InitTempoTiming(void *a, int b);
void CheckFileExistsWhenIdle(void *a, int b);
int IsSceneEnabled(void);
void StartScreenFadeOnce(void *a, int b);
void ShowControlWithParams(void *a, int b, int c, int d, int e);

extern u8 target_021a2760[];
extern s32 target_021a2c24;
extern u8 StartTransferTransitionPrompt[];
extern u8 target_021a0a6c[];
extern u8 target_021e4230[];
extern u8 target_021e423c[];
extern u8 target_021e4248[];
extern u8 target_021e4254[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021e4260[];
extern u8 target_021e426c[];
extern void *Thunk_InitScene_021e3460[];
extern u8 target_021e4278[];
extern u8 target_021e4284[];
extern u8 target_021e4290[];
extern u8 target_021e429c[];
extern u8 target_021e42b0[];
extern u8 target_021e42c4[];
extern u8 target_021e21ac[];
extern u8 target_021e3a64[];
extern u8 target_021e3b64[];
extern u8 target_021e3664[];
extern u8 target_021e35e4[];
extern u8 target_021e36e4[];
extern u8 target_021e3624[];
extern u8 target_021e23ac[];
extern u8 target_021e25ac[];
extern u8 target_021e222c[];
extern u8 SceneThunk_CallMember38Virtual08_021e3440[];
extern u8 target_021e216c[];
extern u8 *target_021cb850;
extern u8 target_021cad24[];
extern Vec2 target_020bfc00;
extern u8 target_021a2b5e;
extern u8 target_020ca010[];
}

#define F(o) (self + (o))
#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(u16 *)(self + (o)))
#define SH(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
struct Pair { u32 v[2]; };
struct Attr2 { u16 low : 10, mid : 2, high : 4; };
struct Spr174 { u8 pad[0x164]; Attr2 a; u8 pad2[0xe]; };
struct Hd38 { u8 pad[0x38]; u8 list[4]; };
struct ObjList { void Add(void *o) { AttachChildToVector_02010eb0(this, o); } };
struct Bit0 { u8 b : 1; };
struct Head { u8 pad[0x38]; };
struct Owner { int dummy; };
struct Scene : Head, Owner {};
#define BASE ((u8 *)static_cast<Owner *>((Scene *)self))
#define G32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#define LOAD_A(o) LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(o) * 12, \
    target_021e4230, 0)
#define LOAD_B(o) LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(o) * 12, \
    target_021e423c, 0)

#define INIT_SPR(a, b, tbl, n) AttachSpriteWidgetToVector(F(a), F(b), tbl, n, BASE, W(0x24d0), W(0x24d4), 0)

struct Gfx {
    u8 p0[0x10]; s32 f10; u8 p14[0x130-0x14]; s32 f130; u8 p134[4]; s32 f138;
    u8 p13c[0x14c-0x13c]; s32 f14c; u8 p150[8]; s32 f158; u8 p15c[0x188-0x15c];
    s32 f188; u8 p18c[4]; s32 f190;
};
extern "C" Gfx target_020c94f4;
static inline void SetupGfx(Gfx *g)
{
    g->f130 = 0;
    g->f188 = 1;
    g->f14c = 1;
    g->f158 = 4;
    g->f190 = 1;
    g->f10 = 0x17;
    g->f138 = 0x13;
    if (target_021a2c24 == 1)
        g->f138 &= ~2;
}
static inline void AddA(u8 *list, u8 *obj) { AttachChildToVector_02010eb0(list, obj); }
static inline void AddB(u8 *obj, u8 *list) { AttachChildToVector_02010eb0(list, obj); }
static inline void AddC(u8 *self, int o) { AttachChildToVector_02010eb0(self + 0x38, self + o); }
extern "C" void InitPreviewSceneDisplay(u8 *self)
{
    u8 *g;

    ReleaseSceneResources_021dffd4(self);
    InitializeScenePromptControls(self);
    LoadMessageBank(target_021a2760, 0xc);
    LoadMessageBank(target_021a2760, 0xd);
    DestructSceneBase(&target_020c94f4);

    target_020c94f4.f130 = 0;
    target_020c94f4.f188 = 1;
    target_020c94f4.f14c = 1;
    target_020c94f4.f158 = 4;
    target_020c94f4.f190 = 1;
    target_020c94f4.f10 = 0x17;
    target_020c94f4.f138 = 0x13;
    if (target_021a2c24 == 1)
        target_020c94f4.f138 &= ~2;
    ApplyDisplaySettings(&target_020c94f4);
    LoadTwoResources(StartTransferTransitionPrompt);

    LOAD_A(0x14);
    LOAD_A(0x24);
    LOAD_B(0x18);
    LOAD_B(0x28);
    LoadCharacterGraphicsFile(0x14, target_021e4248, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e4248, 0, 1);
    LoadSceneCharResource(0x10, target_021e4254, 0, 1);
    LoadSceneCharResource(0x20, target_021e4254, 0, 1);

    ResetBackgroundLayers(target_021a0ad0);
    SetSceneLayerParams(target_021a0b34, 3, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(target_021a0b34, 0);
    FillTilemapRange(target_021a0b48, 0);
    LoadScreenTilemap(target_021a0ad0, target_021e4260, 0, 0);
    LoadScreenTilemap(target_021a0b20, target_021e426c, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;

    for (int i = 0; i < 2; i++)
        LoadScreenTilemap(F(0x2528) + i * 0x14, Thunk_InitScene_021e3460[i], 0, 0);

    W(0x24c8) = LoadAndRegisterPaletteFile(F(0x24d0), target_021e4278, 0);
    W(0x24cc) = LoadAndRegisterTextureFile(F(0x24d4), target_021e4284, 0);
    LoadTwoResources(target_021e4290);
    LoadCanvasCharFileWithFormat(F(0x24d8), target_021e429c, 0, 0);
    LoadScreenTilemap(F(0x2500), target_021e42b0, 0, 0);
    LoadScreenTilemap(F(0x2514), target_021e42c4, 0, 0);

    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    LoadBgPaletteSlot(0x27, 1);

    AttachSpriteWidgetWithCallbacks(F(0x2588), F(0x2670), target_021e21ac, 2, BASE, W(0x24d0), W(0x24d4), 0);
    INIT_SPR(0x2958, 0x2a30, target_021e3a64, 4);
    INIT_SPR(0x2ff0, 0x30c8, target_021e3b64, 0x1b);
    INIT_SPR(0x5798, 0x5870, target_021e3664, 2);
    INIT_SPR(0x5b50, 0x5c28, target_021e35e4, 1);
    INIT_SPR(0x5d98, 0x5e70, target_021e36e4, 2);
    INIT_SPR(0x6150, 0x6228, target_021e3624, 1);
    INIT_SPR(0x6398, 0x6470, target_021e23ac, 8);
    INIT_SPR(0x7968, 0x7a40, target_021e25ac, 0x34);
    INIT_SPR(0x6ff0, 0x70c8, target_021e222c, 6);

    {
        Vec2 v;
        v.x = G32(SceneThunk_CallMember38Virtual08_021e3440, 0xf8);
        v.y = G32(SceneThunk_CallMember38Virtual08_021e3440, 0xfc) - 0x70;
        Vec2 *vp = &v;
        SetWidgetHandler(F(0x2588), BASE, *vp);
    }

    AttachChildToVector_02010eb0(F(0x38), F(0x2588));
    AttachChildToVector_02010eb0(F(0x38), F(0x2958));
    AttachChildToVector_02010eb0(F(0x38), F(0x2ff0));
    AttachChildToVector_02010eb0(F(0x38), F(0x5798));
    AttachChildToVector_02010eb0(F(0x38), F(0x5b50));
    AttachChildToVector_02010eb0(F(0x38), F(0x5d98));
    AttachChildToVector_02010eb0(F(0x38), F(0x6150));
    AttachChildToVector_02010eb0(F(0x38), F(0x7968));
    AttachChildToVector_02010eb0(F(0x38), F(0x6398));
    AttachChildToVector_02010eb0(F(0x38), F(0x6ff0));
    AttachChildToVector_02010eb0(F(0x38), F(0xc500));
    AttachChildToVector_02010eb0(F(0x38), F(0xcfd8));
    AttachChildToVector_02010eb0(F(0x38), F(0xc84));
    AttachChildToVector_02010eb0(F(0x38), F(0x19c));
    AttachChildToVector_02010eb0(F(0x38), F(0xc76c));
    AttachChildToVector_02010eb0(F(0x38), F(0xedc));
    AttachChildToVector_02010eb0(F(0x38), F(0xc8dc));
    AttachChildToVector_02010eb0(F(0x38), F(0xc690));
    AttachChildToVector_02010eb0(F(0x38), F(0xcccc));

    if (CheckScriptSceneReady(F(0xcccc))) {
        u8 *obj;
        InitSceneScriptControls(self);
        HideControlAndRefresh(F(0xc8dc));
        *(u8 **)F(0xc934) = BASE;
        SetSpriteAnimParams(F(0xc76c), W(0x24d0), W(0x24d4), 0);
        obj = F(0xc76c);
        (*(void (**)(void *, void *, void *))(*(u8 **)obj + 0x38))(obj, target_021e216c, BASE);
        SetControlVisibility(F(0xc76c), 0);
        B(0xc784) = 1;
        InitSceneScriptSpriteControl(F(0xcccc), W(0x24d0), W(0x24d4), 0, 0xc4);
        *(u8 **)F(0xcd24) = BASE;
        *(u8 **)F(0xcde4) = F(0xc690);
        *(u8 **)F(0xcde8) = F(0xedc);
        *(u8 **)F(0xcdec) = F(0xc76c);
        *(u8 **)F(0xcdf0) = F(0xc8dc);
        *(u8 **)F(0xcde0) = F(0x19c);
        *(u8 **)F(0xcddc) = F(0x2500);
        H(0xcda4) = 0x200;
    }

    InitSceneMessageWindow(self, GetMessageString(target_021a2760, 0xd0001));
    B(0x2334) = 1;
    SetControlVisibility(F(0x2ff0), 1);
    SetControlVisibility(F(0x5798), 0);
    *(u8 **)F(0xd030) = BASE;
    SetControlVisibility(F(0xcfd8), 0);
    SelectNodeEntry(F(0x2588), (s16)W(0x18624));

    for (int i = 0; i < 2; i++) {
        ((Spr174 *)F(0x2670))[i].a.mid = (u8)((i != W(0x18624)) ? 1 : 0);
    }

    if (AreAllSoundPatternsActive(self)) {
        SetControlVisibility(F(0x5b50), 1);
        SetControlVisibility(F(0x5d98), 0);
    } else {
        SetControlVisibility(F(0x5b50), 0);
        SetControlVisibility(F(0x5d98), 1);
    }
    SetControlVisibility(F(0x6150), 0);

    SetSpriteAnimParams(F(0xc500), W(0x24d0), W(0x24d4), 0);
    H(0xc514) = 0x80;
    H(0xc516) = 0x6c;
    *(u8 **)F(0xc558) = BASE;
    SetControlVisibility(F(0xc500), 0);
    *(u8 **)F(0xc6e8) = BASE;
    ((Bit0 *)F(0xc6b1))->b = 1;

    int i;
    u8 *e;
    u8 **gp = &target_021cb850;
    for (i = 0x17; i >= 0; i--) {
        e = F(0x7a40) + (i + 0x18) * 0x170;
        SetSpriteAnimationIndex(e + 0xc8, (s16)(i + 0xac));
        if (DrawGlyphToImageBuffer(self, (*gp) + 0x107 + i * 0x114, e + 0xc8, 0) == 0) {
            SetSpriteAnimationIndex(e + 0xc8, 0xaa);
            g = (*gp);
            if (i >= g[0x102]) {
                SetControlVisibility(F(0x30c8) + i * 0x170, 0);
            } else if (IsSoundPatternInactive_021dff98(g + 0x100, i) == 0) {
                if (i != 0) {
                    u8 *o = F(0x30c8) + i * 0x170;
                    SetSpriteAnimationIndex(o + 0xc8, 0x63);
                } else {
                    u8 *o = F(0x30c8) + i * 0x170;
                    SetSpriteAnimationIndex(o + 0xc8, 0x64);
                }
            }
        }
    }

    if ((*gp)[0x102] != 0) {
        SH(0x6bb4) = *(s16 *)(self + ((*gp)[0x102] + 0x17) * 0x170 + 0x7a54) + 0xd;
        SH(0x6bb6) = *(s16 *)(self + ((*gp)[0x102] + 0x17) * 0x170 + 0x7a56) - 0x20;
    }
    SetSpriteAnimationIndex(F(0xc2e8), (s16)((*gp)[0x101] + 0x65));
    if ((*gp)[0x100] != 0) {
        SetSpriteAnimationIndex(F(0xc458), 0x78);
        SetEntryAnimation(F(0x6d10), 0, 3);
    } else {
        SetControlVisibility(F(0xc390), 0);
    }

    if (target_021a2c24 != 3) {
        int v;
        if (target_021a2c24 != 1)
            v = G32(target_021cad24, 0xb34);
        else
            v = 2;
        SetEntryAnimation(F(0x68c0), 0, v);
    } else {
        SetSpriteAnimationIndex(F(0x6988), 0x46);
    }
    B(0x6dee) = 1;
    StartSlideInFromLeft(F(0x6470), 0x48, 8, BASE, target_020bfc00);
    DrawSceneEditTextLabels_021e1df0(self);
    UpdatePreviewTempoAnimation(self);
    SetPreviewPlaybackTimedAnimation(self);

    for (int i = 0; i < 0x18; i++) {
        if (i >= (*gp)[0x102]) {
            u8 *a = F(0x7a40) + (i + 0x18) * 0x170;
            u8 *b = F(0x30c8) + i * 0x170;
            ((Attr2 *)(a + 0x164))->high = 2;
            ((Attr2 *)(b + 0x164))->high = 2;
        } else {
            u8 *a = F(0x7a40) + (i + 0x18) * 0x170;
            u8 *b = F(0x30c8) + i * 0x170;
            ((Attr2 *)(a + 0x164))->high = 0;
            ((Attr2 *)(b + 0x164))->high = 0;
        }
    }

    SetEntryAnimation(F(0x6a30), 0, target_021a2c24);
    ShowPreviewEntryAnimations(self);
    InitTempoTiming(F(0x1862c), 0);
    W(0x18630) = (*gp)[0x100];
    {
        int v = (*gp)[0x101];
        W(0x18634) = (v == -1) ? 0x78 : v * 10 + 0x3c;
    }

    if (target_021a2b5e == 0) {
        CheckFileExistsWhenIdle(target_020ca010, 0x17);
        if (IsSceneEnabled())
            StartScreenFadeOnce(target_020ca010, 0x162);
    }
    if (target_021a2c24 == 3) {
        SetControlVisibility(F(0x6470), 0);
        target_020c94f4.f138 &= ~2;
    }
    ShowControlWithParams(F(0xc690), 1, 0x10, 1, 1);
    *(Pair *)F(0xc744) = *(Pair *)&target_020bfc00;
}
