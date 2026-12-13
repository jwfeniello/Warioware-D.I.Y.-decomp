/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupStaffRoll ov011_021df8cc_usa_Function
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define SetSceneLayerParams target_02008ddc
#define LoadTileResourceAt target_02008fac
#define AttachChildToVector_02010eb0 target_02010eb0
#define gScreens target_020c94f4
#define SetSpriteAnimParams target_020118bc
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define gNoCallback target_020bfc00
#define LoadTwoResources target_0200136c
#define LoadSceneCharResource target_0200aff0
#define gMessageBank target_021a2760
#define gPalettes target_021a0a6c
#define gStaffPauseButtonLayout target_021e5c84
#define gStaffTargetLayout target_021e4320
#define gStaffDigitLayout target_021e3b38
#define gStaffStageLayout target_021e6084
#define gStaffBoardObjectLayout target_021e4120
#define gStaffPauseLayout target_021e5dcc
#define FreeStaffRollResources target_021e0324
#define InitializeScenePromptControls target_02035678
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadMessageBank target_0200c2e0
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ResetBackgroundLayers target_02009b20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetupStaffSection target_021e06b8
#define AdvanceSequenceCounter target_02001c50
#define InitFallingSceneParticles target_021e23ec
#define UpdateFallingSceneParticles target_021e24f4
#define CheckFileExistsWhenIdle target_0200604c
#define StartScreenFadeOnce target_02005f30
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(o) (*(u8 *)(self + (o)))
#define U32(o) (*(u32 *)(self + (o)))
#define G32(o) (*(s32 *)(gScreens + (o)))
#define OWNER (self != 0 ? self + 0x38 : (u8 *)0)

typedef void (*VFn)(u8 *, int);

extern "C" {
extern u8 gScreens[];
extern u8 target_020ca010[];
extern u8 gMessageBank[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 gSubBg1[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u32 gNoCallback[];
extern const char *target_021e5b7c[];
extern const char *target_021e5b88[];
extern char target_021e638c[];
extern char target_021e6394[];
extern char target_021e63a8[];
extern char target_021e637c[];
extern char target_021e63b4[];
extern char target_021e63c4[];
extern char target_021e63d8[];
extern char target_021e63f0[];
extern char target_021e6404[];
extern char target_021e6418[];
extern char target_021e642c[];
extern char target_021e643c[];
extern char target_021e644c[];
extern char target_021e645c[];
extern char target_021e646c[];
extern u8 gStaffPauseButtonLayout[];
extern u8 gStaffTargetLayout[];
extern u8 gStaffDigitLayout[];
extern u8 gStaffStageLayout[];
extern u8 gStaffBoardObjectLayout[];
extern u8 gStaffPauseLayout[];

void FreeStaffRollResources(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadTwoResources(const char *);
u32 LoadFile(const char *, int);
void NNS_G2dFontInitAuto(void *, u32);
void LoadMessageBank(void *, int);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
int GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(void *, const char *, int);
void LoadCharacterGraphicsFile(int, const char *, int, int);
void LoadSceneCharResource(int, const char *, int, int);
void ResetBackgroundLayers(void *);
void SetSceneLayerParams(void *, int, int);
void FillTilemapRange(void *, int);
void LoadTileResourceAt(void *, int, void *);
void LoadScreenTilemap(void *, const char *, int, int);
u32 LoadAndRegisterPaletteFile(void *, const char *, int);
u32 LoadAndRegisterTextureFile(void *, const char *, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, u32, u32, int);
void SetSpriteAnimParams(void *, u32, u32, int);
void SetSpriteAnimationIndex(void *, int);
void AttachChildToVector_02010eb0(void *, void *);
void SetControlVisibility(void *, int);
void SetupStaffSection(u8 *);
void AdvanceSequenceCounter(void *, u32);
void InitFallingSceneParticles(u8 *);
void UpdateFallingSceneParticles(u8 *);
void CheckFileExistsWhenIdle(void *, int);
void StartScreenFadeOnce(void *, int);
void ShowControlWithParams(void *, int, int, int, int);

#define LOAD_PAL(slot, name) \
    LoadSceneResourceDefault(gPalettes + 12 * GetSpriteShapeSizeIndex(slot), name, 0)

#define MAKE_LIST(a0, a1, tbl, n) \
    AttachSpriteWidgetToVector(self + (a0), self + (a1), tbl, n, OWNER, U32(0x24d0), U32(0x24d4), 0)

#define ADD_CHILD(o) AttachChildToVector_02010eb0(self + 0x38, self + (o))
#define HIDE(o) SetControlVisibility(self + (o), 0)

void SetupStaffRoll(u8 *self)
{
    int i;
    u32 h;
    u8 *p;
    u32 off;

    FreeStaffRollResources(self);
    InitializeScenePromptControls(self);
    LoadTwoResources(target_021e638c);
    h = LoadFile(target_021e6394, 0);
    U32(0x24d8) = h;
    NNS_G2dFontInitAuto(self + 0x24dc, h);
    LoadMessageBank(gMessageBank, 0x3a);
    ResetScreenSettings(gScreens);
    G32(0x14) = 2;
    G32(0x13c) = 2;
    G32(0x34) = 2;
    G32(0x15c) = 2;
    G32(0x20) = 1;
    G32(0x30) = 2;
    G32(0x48) = 1;
    G32(0x148) = 1;
    G32(0x158) = 2;
    G32(0x170) = 1;
    G32(0x188) = 4;
    G32(0x64) = 2;
    G32(0x68) = 0;
    G32(0x6c) = 3;
    G32(0x18c) = 2;
    G32(0x190) = 1;
    G32(0x194) = 3;
    G32(0x198) = 0;
    G32(0x10) = 0x11;
    G32(0x138) = 0x1b;
    ApplyDisplaySettings(gScreens);
    LoadTwoResources(target_021e63a8);

    LOAD_PAL(0x14, target_021e637c);
    LOAD_PAL(0x24, target_021e637c);
    LOAD_PAL(0x18, target_021e63b4);
    LOAD_PAL(0x28, target_021e63b4);

    LoadCharacterGraphicsFile(0x14, target_021e63c4, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021e63d8, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e63c4, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021e63f0, 0, 0);
    LoadCharacterGraphicsFile(0x27, target_021e6404, 0, 0);
    LoadSceneCharResource(0x10, target_021e6418, 0, 1);
    LoadSceneCharResource(0x20, target_021e6418, 0, 1);

    for (i = 0; i < 3; i++) {
        LoadScreenTilemap(self + 0x24e4 + i * 0x14, target_021e5b7c[i], 0, 0);
        LoadScreenTilemap(self + 0x2520 + i * 0x14, target_021e5b88[i], 0, 0);
    }

    ResetBackgroundLayers(gBgLayers);
    for (i = 0; i < 8; i++)
        gBgLayers[0x10 + i * 0x14] = 1;
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);
    SetSceneLayerParams(gBgLayers, 2, 0);
    SetSceneLayerParams(target_021a0b20, 2, 0);
    SetSceneLayerParams(target_021a0af8, 2, 0);
    SetSceneLayerParams(target_021a0b48, 2, 0);
    LoadTileResourceAt(gBgLayers, 0, self + 0x24e4);
    LoadTileResourceAt(target_021a0b20, 0, self + 0x24e4);
    LoadTileResourceAt(target_021a0af8, 0, self + 0x24f8);
    LoadTileResourceAt(target_021a0b48, 0, self + 0x24f8);
    LoadScreenTilemap(gMainBg1, target_021e642c, 0, 0);
    LoadScreenTilemap(gSubBg1, target_021e643c, 0, 0);
    LoadScreenTilemap(target_021a0b5c, target_021e644c, 0, 0);

    U32(0x24c8) = LoadAndRegisterPaletteFile(self + 0x24d0, target_021e645c, 0);
    U32(0x24cc) = LoadAndRegisterTextureFile(self + 0x24d4, target_021e646c, 0);

    MAKE_LIST(0x255c, 0x2634, gStaffPauseButtonLayout, 1);
    MAKE_LIST(0x27a4, 0x287c, gStaffTargetLayout, 0x12);
    MAKE_LIST(0x11f64, 0x1203c, gStaffDigitLayout, 3);
    MAKE_LIST(0x1248c, 0x12564, gStaffStageLayout, 0xb);
    MAKE_LIST(0x13534, 0x1360c, gStaffBoardObjectLayout, 8);
    MAKE_LIST(0x1418c, 0x14264, gStaffPauseLayout, 3);

    for (i = 0; i < 0x50; i++) {
        p = self + 0x4334 + i * 0x170;
        SetSpriteAnimParams(p, U32(0x24d0), U32(0x24d4), 0);
        SetSpriteAnimationIndex(p + 0xc8, 0x25);
        *(u16 *)(p + 0x16c) = 0x18;
        *(s16 *)(p + 0x14) = -0x20;
        *(s16 *)(p + 0x16) = -0x20;
        SetControlVisibility(p, 0);
        AttachChildToVector_02010eb0(self + 0x425c, p);
    }
    for (i = 0; i < 0x18; i++) {
        p = self + 0xb70c + i * 0x170;
        SetSpriteAnimParams(p, U32(0x24d0), U32(0x24d4), 0);
        *(u16 *)(p + 0x16c) = 0x18;
        AttachChildToVector_02010eb0(self + 0xb634, p);
    }
    for (i = 0; i < 0x30; i++) {
        p = self + 0xda64 + i * 0x170;
        SetSpriteAnimParams(p, U32(0x24d0), U32(0x24d4), 0);
        *(u16 *)(p + 0x16c) = 0x18;
        SetControlVisibility(p, 0);
        AttachChildToVector_02010eb0(self + 0xd98c, p);
    }

    ADD_CHILD(0x14790);
    ADD_CHILD(0x1486c);
    ADD_CHILD(0x13534);
    ADD_CHILD(0xb634);
    ADD_CHILD(0x255c);
    ADD_CHILD(0x27a4);
    ADD_CHILD(0x11f64);
    ADD_CHILD(0x425c);
    ADD_CHILD(0x1248c);
    ADD_CHILD(0xd98c);
    ADD_CHILD(0x1418c);
    ADD_CHILD(0x146b4);

    *(u8 **)(self + 0x1470c) = OWNER;
    U8(0x146d5) |= 1;

    for (i = 0; i < 6; i++) {
        p = self + 0x287c;
        SetControlVisibility(p + i * 0x170, 0);
        SetControlVisibility(p + (i + 6) * 0x170, 0);
        SetControlVisibility(p + (i + 12) * 0x170, 0);
    }
    for (i = 0; i < 8; i++)
        SetControlVisibility(self + 0x1360c + i * 0x170, 0);

    HIDE(0x14790);
    HIDE(0x1486c);
    SetControlVisibility(self + 0x12564, 1);
    p = self + 0x12564;
    ((VFn)(*(u32 **)p)[4])(p, 0xa000);
    HIDE(0x126d4);
    HIDE(0x12844);
    HIDE(0x12e04);
    HIDE(0x12f74);
    HIDE(0x130e4);
    HIDE(0x13254);
    HIDE(0x1418c);

    U8(0x14948) = 0;
    U32(0x14964) = 0;
    SetupStaffSection(self);
    U32(0x14950) = 0;
    off = (*(u32 **)self)[-3];
    AdvanceSequenceCounter(self + 0x1494c, *(u32 *)(self + off + 0x1c));
    InitFallingSceneParticles(self);
    UpdateFallingSceneParticles(self);

    U32(0x15084) = 0x30000;
    G32(0x1f8) = 0x30;
    CheckFileExistsWhenIdle(target_020ca010, 0x3f);
    StartScreenFadeOnce(target_020ca010, 0x242);
    ShowControlWithParams(self + 0x146b4, 1, 0x10, 1, 1);
    U32(0x14768) = gNoCallback[0];
    U32(0x1476c) = gNoCallback[1];

    for (i = 0; i < 6; i++) {
        p = self + 0x287c + (i + 12) * 0x170 + 0x164;
        *(u16 *)p = (u16)((*(u16 *)p & ~0xf000) | 0x6000);
    }
}
}
