/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadScreenTilemap target_02009380
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadPaletteFile_02007a6c target_02007a6c
#define AttachSpriteWidgetToVector target_020114b0
#define SetEntryAnimation target_02011960
#define LoadSceneResourceDefault target_02007a58
#define ShutdownSceneAndExit_021e100c target_021e100c
#define LoadMessageBank target_0200c2e0
#define LoadTwoResources target_0200136c
#define LoadSceneCharResource target_0200aff0
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadBgPaletteSlot target_020085c0
#define MathOp208f764ThenConvert target_0208f6e8
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define FreeSceneResources_021e0f54 target_021e0f54
#define DeletingDestructSoundEditorScene_021e0fa0 target_021e0fa0
#define SelectScenePaletteIfChanged target_021e1020
#define ArrangeSoundPreviewBank target_021e037c
#define FreeSceneBuffers target_021df56c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define CheckScriptSceneReady target_02046d6c
#define InitSceneScriptControls target_02039d9c
#define StartSlideInFromLeft target_0200f3b4
#define ShowBackgroundMessageForSelection target_021dfce8
#define CopyTilemap target_02008fe0
#define ShowControlWithParams target_02012198
#define DisplayMenuDateAndTime target_021e014c
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 target_021a2760[];
extern "C" u8 target_020c94f4[];
extern "C" u8 FreeSceneResources_021e0f54[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_021e0f64[];
extern "C" u8 target_021e0f78[];
extern "C" u8 target_021e0f8c[];
extern "C" u8 DeletingDestructSoundEditorScene_021e0fa0[];
extern "C" u8 target_021e0fb4[];
extern "C" u8 target_021e0fc8[];
extern "C" u8 target_021e0fdc[];
extern "C" u8 target_021e0ff0[];
extern "C" u8 ShutdownSceneAndExit_021e100c[];
extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0b20[];
extern "C" u8 target_021a0b34[];
extern "C" u8 SelectScenePaletteIfChanged[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_021e1034[];
extern "C" u8 target_021a0ae4[];
extern "C" u32 target_021e0628[];
extern "C" u32 target_021e063c[];
extern "C" u8 target_021e104c[];
extern "C" u8 target_021e1064[];
extern "C" u8 target_021e1078[];
extern "C" u8 target_021e0c94[];
extern "C" u8 target_021e03f0[];
extern "C" u8 target_021e0994[];
extern "C" u8 target_021e03b0[];
extern "C" s32 target_021e0580[];
extern "C" u32 target_021a2b88;
extern "C" u32 ArrangeSoundPreviewBank[];
extern "C" u8 target_021a2d24[];
extern "C" u32 target_020bfc00[];
extern "C" u32 target_021e0678[];
extern "C" u32 target_021e0650[];
extern "C" u32 target_021e0664[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_021e108c[];
extern "C" u8 target_021e1098[];
extern "C" u8 target_021a4d24[];
extern "C" u8 target_021cad24[];

extern "C" s32 FreeSceneBuffers(...);
extern "C" s32 LoadMessageBank(...);
extern "C" s32 DestructSceneBase(...);
extern "C" s32 ApplyDisplaySettings(...);
extern "C" s32 LoadTwoResources(...);
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" s32 LoadSceneResourceDefault(...);
extern "C" s32 LoadPaletteFile_02007a6c(...);
extern "C" s32 LoadCharacterGraphicsFile(...);
extern "C" s32 LoadSceneCharResource(...);
extern "C" s32 ResetBackgroundLayers(...);
extern "C" s32 ReloadBackgroundPalettes(...);
extern "C" s32 SetSceneLayerParams(...);
extern "C" s32 LoadScreenTilemap(...);
extern "C" s32 FillTilemapRange(...);
extern "C" s32 LoadCanvasCharFileWithFormat(...);
extern "C" s32 LoadAndRegisterPaletteFile(...);
extern "C" s32 LoadAndRegisterTextureFile(...);
extern "C" s32 LoadBgPaletteSlot(...);
extern "C" s32 AttachSpriteWidgetToVector(...);
extern "C" s32 AttachChildToVector_02010eb0(...);
extern "C" s32 CheckScriptSceneReady(...);
extern "C" s32 InitSceneScriptControls(...);
extern "C" s32 SetEntryAnimation(...);
extern "C" s32 StartSlideInFromLeft(...);
extern "C" s32 ShowBackgroundMessageForSelection(...);
extern "C" s32 CopyTilemap(...);
extern "C" s32 MathOp208f764ThenConvert(...);
extern "C" s32 ShowControlWithParams(...);
extern "C" s32 DisplayMenuDateAndTime(...);
extern "C" s32 ConfigurePromptActions_02038290(...);
extern "C" s32 GetMessageString(...);
extern "C" s32 SizePromptToText(...);
extern "C" s32 ConfigurePromptWindow_02038514(...);

#define PW(o) (*(s32 *)(p + (o)))
#define GW(o) (*(s32 *)(target_020c94f4 + (o)))
#define SLOT(r) (target_021a0a6c + (r) * 0xc)
#define NODE(p) ((p) != 0 ? (p) + 0x38 : 0)

extern "C" void ov001_021deaa4_usa_Function(u8 *p)
{
    s32 i;
    s32 r;

    FreeSceneBuffers(p);
    LoadMessageBank(target_021a2760, 1);
    LoadMessageBank(target_021a2760, 2);
    DestructSceneBase(target_020c94f4);
    GW(0x130) = 2;
    GW(0x10) = 0x13;
    GW(0x138) = 0x1b;
    GW(0x18c) = 0;
    GW(0x190) = 1;
    GW(0x194) = 2;
    GW(0x198) = 3;
    GW(0x13c) = 1;
    GW(0x14c) = 1;
    GW(0x160) = 1;
    GW(0x178) = 1;
    GW(0x148) = 1;
    GW(0x158) = 5;
    GW(0x170) = 3;
    GW(0x188) = 7;
    ApplyDisplaySettings(target_020c94f4);
    LoadTwoResources(FreeSceneResources_021e0f54);

    r = GetSpriteShapeSizeIndex(0x14);
    LoadSceneResourceDefault(SLOT(r), target_021e0f64, 0);
    r = GetSpriteShapeSizeIndex(0x18);
    LoadSceneResourceDefault(SLOT(r), target_021e0f78, 0);
    r = GetSpriteShapeSizeIndex(0x28);
    LoadSceneResourceDefault(SLOT(r), target_021e0f78, 0);
    r = GetSpriteShapeSizeIndex(0x24);
    LoadPaletteFile_02007a6c(SLOT(r), target_021e0f8c, 0x40, 0x40, 0xe0);
    r = GetSpriteShapeSizeIndex(0x24);
    LoadPaletteFile_02007a6c(SLOT(r), DeletingDestructSoundEditorScene_021e0fa0, 0x100, 0x100, 0x20);
    r = GetSpriteShapeSizeIndex(0x24);
    LoadPaletteFile_02007a6c(SLOT(r), target_021e0fb4, 0x120, 0x120, 0x20);

    LoadCharacterGraphicsFile(0x14, target_021e0fc8, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e0fdc, 0, 1);
    LoadCharacterGraphicsFile(0x27, target_021e0ff0, 0, 1);
    LoadSceneCharResource(0x10, ShutdownSceneAndExit_021e100c, 0, 1);
    LoadSceneCharResource(0x20, ShutdownSceneAndExit_021e100c, 0, 1);
    ResetBackgroundLayers(target_021a0ad0);
    ReloadBackgroundPalettes(target_021a0ad0);
    SetSceneLayerParams(target_021a0b20, 3, 0);
    SetSceneLayerParams(target_021a0b34, 3, 0);
    LoadScreenTilemap(target_021a0ad0, SelectScenePaletteIfChanged, 0, 0);
    LoadScreenTilemap(target_021a0b5c, target_021e1034, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    FillTilemapRange(target_021a0ae4, 0);

    for (i = 0; i < 5; i++) {
        LoadCanvasCharFileWithFormat(p + 0x24d8 + i * 0x28, target_021e0628[i], 0, 1);
        LoadScreenTilemap(p + 0x25a0 + i * 0x14, target_021e063c[i], 0, 0);
    }
    LoadScreenTilemap(p + 0x2604, target_021e104c, 0, 0);
    PW(0x24c8) = LoadAndRegisterPaletteFile(p + 0x24d0, target_021e1064, 0);
    PW(0x24cc) = LoadAndRegisterTextureFile(p + 0x24d4, target_021e1078, 0);
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);

    AttachSpriteWidgetToVector(p + 0x263c, p + 0x2714, target_021e0c94, 0xb, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x36e4, p + 0x37bc, target_021e03f0, 2, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x3a9c, p + 0x3b74, target_021e0994, 2, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x3e54, p + 0x3f2c, target_021e03b0, 1, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x263c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x36e4);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x3a9c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x3e54);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x409c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x4178);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x19c);

    if (CheckScriptSceneReady(p + 0x4178) != 0) {
        InitSceneScriptControls(p);
        PW(0x41d0) = (s32)NODE(p);
        PW(0x4290) = (s32)(p + 0x409c);
        PW(0x4294) = (s32)(p + 0xedc);
        PW(0x4460) = target_021e0580[0x90 / 4];
        PW(0x4464) = target_021e0580[0x94 / 4] - 0x70;
    }

    s32 found = target_021a2b88 != 0;
    for (i = 0; i <= 4; i++) {
        if (target_021a2d24[ArrangeSoundPreviewBank[i] + 0x2b1c] != 0) {
            if (!found)
                target_021a2b88 = i;
            found = 1;
        } else {
            SetEntryAnimation(p + 0x2714 + i * 0x170, 0, 1);
            PW(i * 0x170 + 0x2780) = target_020bfc00[0];
            PW(i * 0x170 + 0x2784) = target_020bfc00[1];
        }
    }

    r = GetSpriteShapeSizeIndex(0x24);
    LoadPaletteFile_02007a6c(SLOT(r), target_021e0678[target_021a2b88], 0, 0, 0x40);
    LoadCharacterGraphicsFile(0x25, target_021e0628[target_021a2b88], 0, 1);
    LoadCharacterGraphicsFile(0x26, target_021e0650[target_021a2b88], 0, 1);
    LoadScreenTilemap(target_021a0b34, target_021e063c[target_021a2b88], 0, 0);
    LoadScreenTilemap(target_021a0b48, target_021e0664[target_021a2b88], 0, 0);
    for (i = 5; i <= 9; i++)
        SetEntryAnimation(p + 0x2714 + i * 0x170, 0, 0);
    SetEntryAnimation(p + 0x2714 + (target_021a2b88 + 5) * 0x170, 0, 1);
    SetEntryAnimation(p + 0x3574, 0, target_021a2b88);
    {
        u8 *e = p + 0x2714 + target_021a2b88 * 0x170;
        s16 y = *(s16 *)(e + 0x16);
        s16 x = *(s16 *)(e + 0x14);
        *(s16 *)(p + 0x3588) = x;
        *(s16 *)(p + 0x358a) = y;
    }
    StartSlideInFromLeft(p + 0x3f2c, 0x68, 8, NODE(p), target_020bfc00[0], target_020bfc00[1]);
    ShowBackgroundMessageForSelection(p);
    PW(0x40f4) = (s32)NODE(p);
    p[0x40bd] = (p[0x40bd] & ~1) | 1;
    FillTilemapRange(target_021a0b20, 0);
    CopyTilemap(target_021a0b20, 0, 4, p + 0x2604);
    GW(0x1b4) = -0x22;
    GW(0x1b8) = -0x25;
    GW(0x1ac) = 0x8e;
    GW(0x1b0) = 0x82;
    r = MathOp208f764ThenConvert(PW(0x448c));
    GW(0x19c) = r;
    GW(0x1a0) = 0;
    GW(0x1a4) = 0;
    GW(0x1a8) = r;
    GW(0x1cc) = 0x9a;
    GW(0x1d0) = 0x9a;
    r = MathOp208f764ThenConvert(PW(0x4490));
    GW(0x1bc) = r;
    GW(0x1c0) = 0;
    GW(0x1c4) = 0;
    GW(0x1c8) = r;
    ShowControlWithParams(p + 0x409c, 1, 0x10, 1, 1);
    PW(0x4150) = target_020bfc00[0];
    PW(0x4154) = target_020bfc00[1];
    LoadTwoResources(target_021e108c);
    LoadScreenTilemap(p + 0x2618, target_021e1098, 0, 0);

    if ((*(u32 *)(target_021a4d24 + 0xb2c) & 0x1000) == 0) {
        DisplayMenuDateAndTime(p);
        s32 z0 = target_020bfc00[0];
        s32 z1 = target_020bfc00[1];
        ConfigurePromptActions_02038290(p, 0, target_021e0580[0x50 / 4], target_021e0580[0x54 / 4] - 0x70,
                        target_021e0580[0], target_021e0580[1] - 0x70, z0, z1, z0, z1, z0, z1);
    } else if (target_021cad24[0xb28] != 0) {
        r = GetMessageString(target_021a2760, 0x10008);
        SizePromptToText(p, p + 0x2618, r, 0x200, 1, 0xb, 0xc, 0x14);
        ConfigurePromptWindow_02038514(p, target_020bfc00[0], target_020bfc00[1], target_020bfc00[0], target_020bfc00[1]);
        target_021cad24[0xb28] = 0;
    } else if (target_021cad24[0xb29] != 0) {
        r = GetMessageString(target_021a2760, 0x10009);
        SizePromptToText(p, p + 0x2618, r, 0x200, 1, 0xb, 0xc, 0x14);
        ConfigurePromptWindow_02038514(p, target_021e0580[0x68 / 4], target_021e0580[0x6c / 4] - 0x70,
                        target_020bfc00[0], target_020bfc00[1]);
        target_021cad24[0xb29] = 0;
    }
}
