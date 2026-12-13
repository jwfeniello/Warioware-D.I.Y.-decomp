/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpComicHome ov014_021defd8_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadBgPaletteSlot target_020085c0
#define AttachSpriteWidgetToVector target_020114b0
#define gBgLayers target_021a0ad0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define InitCanvasSurface target_01ff82f0
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadMessageBank target_0200c2e0
#define SetSpriteAnimParams target_020118bc
#define gNoCallback target_020bfc00
#define gPalettes target_021a0a6c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define AllocateTileBuffer target_02008d08
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define SetAnimationCallback target_0200ee5c
#define StartSlideInFromLeft target_0200f3b4
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define InitializeScenePromptControls target_02035678
#define ResetGlobalMask1E8 target_02038dd0
#define InitSceneMessageWindow target_02038de4
#define InitSceneScriptControls target_02039d9c
#define IsSceneEnabled target_02039dbc
#define LoadKeyboard target_0203ac8c
#define HideControlAndRefresh target_02045e50
#define SetUpEventProcSprite target_02046ca8
#define CheckScriptSceneReady target_02046d6c
#define ReleaseComicHomeResources target_021dfc24
#define ShowComicHomeTab target_021e18a8
#define ChooseComicPanel target_021e1c78
#define DrawComicTitle target_021e1dd8
#define DrawComicPanelThumbnails target_021e1f4c
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
#define gComicHomeTab target_021a2c10
#define gComicGuidePose target_021a2c18
#define gComicSelectedPanel target_021a2c28
#define gSaveManagerHigh target_021cad24
#define gComicHomeCallbacks target_021e2c00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 InitCanvasSurface(...);
s32 LoadCanvasCharFileWithFormat(...);
s32 LoadTwoResources(...);
s32 ResetScreenSettings(...);
s32 ApplyDisplaySettings(...);
s32 StartScreenFadeOnce(...);
s32 CheckFileExistsWhenIdle(...);
s32 LoadBackgroundDefault(...);
s32 LoadBgPaletteSlot(...);
s32 LoadCharacterGraphicsFile(...);
s32 AllocateTileBuffer(...);
s32 LoadScreenTilemap(...);
s32 ResetBackgroundLayers(...);
s32 ReloadBackgroundPalettes(...);
s32 SetSpriteAnimationIndex(...);
s32 LoadSceneCharResource(...);
s32 LoadAndRegisterPaletteFile(...);
s32 LoadAndRegisterTextureFile(...);
s32 LoadMessageBank(...);
s32 GetMessageString(...);
s32 SeekControlAnimationToEnd(...);
s32 SetControlVisibility(...);
s32 SetAnimationCallback(...);
s32 StartSlideInFromLeft(...);
s32 AttachChildToVector_02010eb0(...);
s32 AttachSpriteWidgetToVector(...);
s32 SetSpriteAnimParams(...);
s32 SetEntryAnimation(...);
s32 SelectNodeEntry(...);
s32 SetWidgetHandler(...);
s32 AttachSpriteWidgetWithCallbacks(...);
s32 InitializeScenePromptControls(...);
s32 ResetGlobalMask1E8(...);
s32 InitSceneMessageWindow(...);
s32 InitSceneScriptControls(...);
s32 IsSceneEnabled(...);
s32 LoadKeyboard(...);
s32 HideControlAndRefresh(...);
s32 SetUpEventProcSprite(...);
s32 CheckScriptSceneReady(...);
s32 ReleaseComicHomeResources(...);
s32 ShowComicHomeTab(...);
s32 ChooseComicPanel(...);
s32 DrawComicTitle(...);
s32 DrawComicPanelThumbnails(...);

extern u8 gNoCallback[];
extern u8 gScreens[];
extern u8 target_020ca010[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 gSubBg1[];
extern u8 gMessageBank[];
extern s32 gComicHomeTab;
extern s32 gComicGuidePose;
extern s32 gEditLock;
extern s32 gComicSelectedPanel;
extern u8 gSaveManagerHigh[];
extern u8 target_021e273c[];
extern u8 target_021e277c[];
extern u8 target_021e27bc[];
extern u8 target_021e283c[];
extern u8 gComicHomeCallbacks[];
extern u32 target_021e2c98[];
extern u8 target_021e2e9c[];
extern u8 target_021e2f1c[];
extern u8 target_021e2f9c[];
extern u8 target_021e30a4[];
extern u8 target_021e335c[];
extern u8 target_021e345c[];
extern u8 target_021e369c[];
extern u8 target_021e395c[];
extern u8 target_021e3968[];
extern u8 target_021e3974[];
extern u8 target_021e3980[];
extern u8 target_021e398c[];
extern u8 target_021e3998[];
extern u8 target_021e39a8[];
extern u8 target_021e39b4[];
extern u8 target_021e39c0[];
extern u8 target_021e39cc[];
extern u8 target_021e39e0[];
extern u8 target_021e39f4[];
}

typedef void (*VFunc2)(void *, void *, void *);
typedef void (*VFunc0)(void *);

#define W(o) (*(u32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
#define BASE (p != 0 ? p + 0x38 : (u8 *)0)

extern "C" void SetUpComicHome(u8 *p) {
    u8 *g;
    u8 *t;
    s32 i;
    s32 v;
    u8 *obj;

    ReleaseComicHomeResources(p);
    InitializeScenePromptControls(p);
    LoadMessageBank(gMessageBank, 0x1a);
    LoadMessageBank(gMessageBank, 0x1b);
    g = gScreens;
    ResetScreenSettings(g);
    *(u32 *)(g + 0x130) = 0;
    *(u32 *)(g + 0x138) = 0x13;
    if (gEditLock == 1) {
        *(u32 *)(g + 0x138) &= ~2;
    }
    *(u32 *)(g + 0x190) = 1;
    *(u32 *)(g + 0x14c) = 1;
    *(u32 *)(g + 0x158) = 4;
    *(u32 *)(g + 0x188) = 5;
    *(u32 *)(g + 0x4) = 0;
    *(u32 *)(g + 0x10) = 0x17;
    *(u32 *)(g + 0x48) = 3;
    ApplyDisplaySettings(g);
    LoadTwoResources(target_021e395c);
    LoadBackgroundDefault(gPalettes, 0x34, target_021e3968, 0);
    LoadBackgroundDefault(gPalettes, 0x38, target_021e3974, 0);
    LoadCharacterGraphicsFile(0x14, target_021e3980, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021e3980, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e3980, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021e3980, 0, 1);
    LoadSceneCharResource(0x30, target_021e398c, 0, 1);
    InitCanvasSurface(p + 0x2500, 0x18, 0x10);
    H(0x2514) = 0;
    for (i = 0; i < 4; i++) {
        InitCanvasSurface(p + 0x2528 + i * 0x28, 8, 8);
        H(0x253c + i * 0x28) = 0;
    }
    ResetBackgroundLayers(gBgLayers);
    AllocateTileBuffer(gSubBg1, 3);
    ReloadBackgroundPalettes(gBgLayers);
    gBgLayers[0x60] = 1;
    gBgLayers[0x74] = 1;
    gBgLayers[0x9c] = 1;
    gBgLayers[0x10] = 1;
    gBgLayers[0x24] = 1;
    gBgLayers[0x38] = 1;
    LoadScreenTilemap(p + 0x25c8, target_021e3998, 0, 0);
    for (i = 0; i < 2; i++) {
        LoadScreenTilemap(p + 0x25dc + i * 0x14, target_021e2c98[i], 0, 0);
    }
    W(0x24c8) = LoadAndRegisterPaletteFile(p + 0x24d0, target_021e39a8, 0);
    W(0x24cc) = LoadAndRegisterTextureFile(p + 0x24d4, target_021e39b4, 0);
    LoadTwoResources(target_021e39c0);
    LoadCanvasCharFileWithFormat(p + 0x24d8, target_021e39cc, 0, 0);
    LoadScreenTilemap(p + 0x2604, target_021e39e0, 0, 0);
    LoadScreenTilemap(p + 0x2618, target_021e39f4, 0, 0);
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    LoadBgPaletteSlot(0x27, 1);

    AttachSpriteWidgetToVector(p + 0x5f54, p + 0x602c, target_021e283c, 4, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x5fac) = (u32)BASE;
    SetEntryAnimation(p + 0x647c, 0, gEditLock);
    v = gEditLock;
    if (v == 0 || v == 4) {
        SetEntryAnimation(p + 0x630c, 0, *(u32 *)(gSaveManagerHigh + 0xb38));
    } else {
        SetEntryAnimation(p + 0x630c, 0, 2);
    }
    AttachSpriteWidgetToVector(p + 0x65ec, p + 0x66c4, target_021e273c, 1, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x6644) = (u32)BASE;
    t = gComicHomeCallbacks;
    StartSlideInFromLeft(p + 0x66c4, 0x48, 8, BASE, *(u32 *)(t + 0x188), *(s32 *)(t + 0x18c) - 0x70);
    SetSpriteAnimationIndex(p + 0x678c, (s16)(gComicGuidePose + 0x4b));
    AttachSpriteWidgetWithCallbacks(p + 0x262c, p + 0x2714, target_021e27bc, 2, BASE, W(0x24d0), W(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x29fc, p + 0x2ad4, target_021e335c, 4, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x2a54) = (u32)BASE;
    AttachSpriteWidgetToVector(p + 0x3094, p + 0x316c, target_021e2e9c, 2, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x30ec) = (u32)BASE;
    AttachSpriteWidgetToVector(p + 0x344c, p + 0x3524, target_021e30a4, 3, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x34a4) = (u32)BASE;
    AttachSpriteWidgetToVector(p + 0x3974, p + 0x3a4c, target_021e2f1c, 2, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x39cc) = (u32)BASE;
    AttachSpriteWidgetToVector(p + 0x3d2c, p + 0x3e04, target_021e345c, 9, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x3d84) = (u32)BASE;
    AttachSpriteWidgetToVector(p + 0x4af4, p + 0x4bcc, target_021e2f9c, 2, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x4b4c) = (u32)BASE;
    AttachSpriteWidgetToVector(p + 0x4eac, p + 0x4f84, target_021e369c, 0xb, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x4f04) = (u32)BASE;
    B(0x5bc0) = 0;
    AttachChildToVector_02010eb0(p + 0x38, p + 0x262c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x29fc);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x3094);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x344c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x3974);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x3d2c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x4af4);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x4eac);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x65ec);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x5f54);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x6834);
    AttachChildToVector_02010eb0(p + 0x38, p + 0xc84);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x7318);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x19c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x6aa0);
    AttachChildToVector_02010eb0(p + 0x38, p + 0xedc);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x6c10);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x69c4);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x7000);

    if (CheckScriptSceneReady(p + 0x7000)) {
        InitSceneScriptControls(p);
        HideControlAndRefresh(p + 0x6c10);
        W(0x6c68) = (u32)BASE;
        SetSpriteAnimParams(p + 0x6aa0, W(0x24d0), W(0x24d4), 0);
        obj = p + 0x6aa0;
        ((VFunc2)(*(u32 *)(*(u32 *)obj + 0x38)))(obj, target_021e277c, BASE);
        SetControlVisibility(p + 0x6aa0, 0);
        B(0x6ab8) = 1;
        SetUpEventProcSprite(p + 0x7000, W(0x24d0), W(0x24d4), 0, 0x53);
        W(0x7058) = (u32)BASE;
        W(0x7118) = (u32)(p + 0x69c4);
        W(0x711c) = (u32)(p + 0xedc);
        W(0x7120) = (u32)(p + 0x6aa0);
        W(0x7124) = (u32)(p + 0x6c10);
        W(0x7114) = (u32)(p + 0x19c);
        W(0x7110) = (u32)(p + 0x2604);
        H(0x70d8) = 0x280;
    }
    InitSceneMessageWindow(p, GetMessageString(gMessageBank, 0x1b0001));
    B(0x2334) = 1;
    W(0x7370) = (u32)BASE;
    LoadKeyboard(p + 0x7318, 0x370, 9, 0x68, 0x34);
    B(0x1293e) = 0;
    H(0x12942) = 2;
    SetSpriteAnimationIndex(p + 0x12180, 2);
    SetControlVisibility(p + 0x7318, 0);
    SetControlVisibility(p + 0xc84, 0);
    SetSpriteAnimParams(p + 0x6834, W(0x24d0), W(0x24d4), 0);
    H(0x6848) = 0x80;
    H(0x684a) = 0x6c;
    W(0x688c) = (u32)BASE;
    SetControlVisibility(p + 0x6834, 0);
    W(0x6a1c) = (u32)BASE;
    B(0x69e5) = (B(0x69e5) & ~1) | 1;
    SetWidgetHandler(p + 0x262c, BASE, *(u32 *)(t + 0x180), *(s32 *)(t + 0x184) - 0x70);
    SelectNodeEntry(p + 0x262c, (s16)gComicHomeTab);
    DrawComicTitle(p);
    DrawComicPanelThumbnails(p);
    ChooseComicPanel(p, gComicSelectedPanel);
    ShowComicHomeTab(p);
    if (gEditLock == 3) {
        ((VFunc0)(*(u32 *)(*(u32 *)p + 0x40)))(p);
        ResetGlobalMask1E8(p);
        SetAnimationCallback(p + 0x66c4, 0, ((u32 *)gNoCallback)[0], ((u32 *)gNoCallback)[1]);
        SeekControlAnimationToEnd(p + 0x66c4);
    }
    CheckFileExistsWhenIdle(target_020ca010, 0x18);
    if (IsSceneEnabled()) {
        StartScreenFadeOnce(target_020ca010, 0x163);
    }
}
