/* WarioWare D.I.Y. USA ov012 021e00d8: scene initialisation (hand written). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define LoadScreenTilemap target_02009380
#define LoadBgPaletteSlot target_020085c0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define FillTilemapRange target_02008e20
#define SetSpriteAnimationIndex target_0200aa2c
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define InitCanvasSurface target_01ff82f0
#define SetEntryAnimation target_02011960
#define SetupScrollerNoOffset target_0200f388
#define LoadMessageBank target_0200c2e0
#define LoadBackgroundDefault target_02007f08
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetControlOffsetX target_0200f520
#define SetBgScrollY target_0200f580
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define GetSpriteTileNumber target_0200aa84
#define CopyTilesWithDefault2 target_01ff8898
#define ReleaseSceneResources_021e18f4 target_021e18f4
#define InitializeScenePromptControls target_02035678
#define ApplyDisplaySettings target_02003e9c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define ResetBackgroundLayers target_02009b20
#define SetSceneLayerParams target_02008ddc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define SetWidgetHandler target_02011dbc
#define StartSlideInFromLeft target_0200f3b4
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define MoveControlToControl target_0200ef78
#define SetWidgetPositionX target_0200f5e0
#define SetControlOffsetYAndRefresh target_0200f67c
#define CheckScriptSceneReady target_02046d6c
#define InitSceneScriptControls target_02039d9c
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define GetMessageString target_0200c3cc
#define InitSceneMessageWindow target_02038de4
#define InitTempoTiming target_020346e8
#define ApplyTextFieldBuffer target_02037518
#define CreateMicrogamePreviewRuntime target_021e7014
#define GetFreeObjectTileCount target_0203135c
#define SetCreationCapacitySprite target_021e87d4
#define RefreshObjectSlotButtons target_021e8460
#define DrawSongOverviewNotes target_021e8c5c
#define SetSpriteAnimationFromGlobalOffset target_021e7c48
#define FreeHeapLocked target_0200274c
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define ClearTextFieldTerminator target_020315e4
#define DrawRemappedSpriteText target_02039bd8
#define SelectNodeEntry target_02011cc8
#define RefreshCreationModeScreen target_021e9884
#define UpdateCreationModeWidgets target_021e9768
#define ResetGlobalMask1E8 target_02038dd0
#define SetAnimationCallback target_0200ee5c
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define StartScreenFadeOnce target_02005f30
#define SetPrimarySceneVariant target_021ef200
#define SetStageLayerBlendLevel target_021ed250
#define ShowTransferSelectionPrompt target_021ee190
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(...);

extern "C" {
void ReleaseSceneResources_021e18f4(...);
void InitializeScenePromptControls(...);
void LoadMessageBank(...);
void ApplyDisplaySettings(...);
void LoadTwoResources(...);
void LoadBackgroundDefault(...);
void LoadCharacterGraphicsFile(...);
void LoadSceneCharResource(...);
void InitCanvasSurface(...);
void ResetBackgroundLayers(...);
void SetSceneLayerParams(...);
void FillTilemapRange(...);
void LoadScreenTilemap(...);
s32 LoadAndRegisterPaletteFile(...);
s32 LoadAndRegisterTextureFile(...);
void LoadCanvasCharFileWithFormat(...);
void LoadBgPaletteSlot(...);
void AttachSpriteWidgetWithCallbacks(...);
void AttachSpriteWidgetToVector(...);
void SetWidgetHandler(...);
void SetControlOffsetX(...);
void SetBgScrollY(...);
void SetEntryAnimation(...);
void SetControlVisibility(...);
void StartSlideInFromLeft(...);
void SetupScrollerNoOffset(...);
void CloseControlIfOpen(...);
void SetAnimationActive(...);
void SeekControlAnimationToEnd(...);
void ClearFlagAndRefresh_0200d49c(...);
void SetSpriteAnimParams(...);
void SetSpriteAnimationIndex(...);
void AttachChildToVector_02010eb0(...);
void MoveControlToControl(...);
void SetWidgetPositionX(...);
void SetControlOffsetYAndRefresh(...);
s32 CheckScriptSceneReady(...);
void InitSceneScriptControls(...);
void HideControlAndRefresh(...);
void InitSceneScriptSpriteControl(...);
s32 GetMessageString(...);
void InitSceneMessageWindow(...);
void InitTempoTiming(...);
s32 GetSpriteTileNumber(...);
void CopyTilesWithDefault2(...);
void ApplyTextFieldBuffer(...);
void CreateMicrogamePreviewRuntime(...);
void target_021e7318(...);
s32 GetFreeObjectTileCount(...);
void SetCreationCapacitySprite(...);
void RefreshObjectSlotButtons(...);
void target_021e896c(...);
void DrawSongOverviewNotes(...);
void target_021e914c(...);
void SetSpriteAnimationFromGlobalOffset(...);
void FreeHeapLocked(...);
s32 LoadFile(...);
void NNS_G2dFontInitAuto(...);
s32 ClearTextFieldTerminator(...);
void DrawRemappedSpriteText(...);
void SelectNodeEntry(...);
void RefreshCreationModeScreen(...);
void UpdateCreationModeWidgets(...);
void ResetGlobalMask1E8(...);
void SetAnimationCallback(...);
void CheckFileExistsWhenIdle(...);
s32 IsSceneEnabled(...);
void StartScreenFadeOnce(...);

extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern s32 target_021a2c24;
extern u8 target_021ef1d0[];
extern u8 target_021a0a6c[];
extern u8 target_021ef1dc[];
extern u8 target_021ef1e8[];
extern u8 target_021ef1f4[];
extern u8 SetPrimarySceneVariant[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021ef20c[];
extern u8 target_021ef21c[];
extern u8 target_021ef22c[];
extern u8 target_021ef23c[];
extern void *target_021ed170[];
extern u8 target_021ef24c[];
extern u8 target_021ef25c[];
extern u8 target_021ef26c[];
extern u8 target_021ef278[];
extern u8 target_021ef284[];
extern u8 target_021ef290[];
extern u8 target_021ef2a4[];
extern u8 target_021ef2bc[];
extern u8 target_021ef2d0[];
extern u8 target_021ef2e4[];
extern u8 target_021ef2f8[];
extern u8 target_021ef30c[];
extern u8 target_021ea2d8[];
extern u8 target_021ed7d0[];
extern u8 SetStageLayerBlendLevel[];
extern u8 target_021ed2d0[];
extern u8 target_021ed8d0[];
extern u8 target_021ed350[];
extern u8 target_021edcd0[];
extern u8 ShowTransferSelectionPrompt[];
extern u8 target_021ea218[];
extern u8 target_021ea3d8[];
extern u8 target_021ee910[];
extern u8 target_021ea258[];
extern u8 target_021ea4d8[];
extern u8 target_021ea5d8[];
extern u8 target_021edb50[];
extern u8 target_021eb8d8[];
extern u8 target_021ea918[];
extern u8 target_021ea6d8[];
extern u8 target_021ed458[];
extern u8 target_021ed518[];
extern u8 target_021ed9d0[];
extern u8 target_021eab58[];
extern u8 target_021eb018[];
extern u8 target_021ecd00[];
extern u8 target_021cad24[];
extern u8 target_021a2b66;
extern s32 target_021a2cb0;
extern s32 target_020bfc00[];
extern s32 target_021a2ca8;
extern u8 *target_021cb850;
extern u8 target_021ea1d8[];
extern u8 target_021ef320[];
extern u8 target_021ef328[];
extern u8 target_020ca010[];
}

#define A(off) (s + (off))
#define F32(off) (*(s32 *)(s + (off)))
#define F16(off) (*(s16 *)(s + (off)))
#define G32(sym, off) (*(s32 *)((u8 *)(sym) + (off)))
#define SUB38 ((s != 0) ? (s + 0x38) : (u8 *)0)
#define RES0 F32(0x24d0)
#define RES1 F32(0x24d4)
#define LOAD_SET(fn, off, off2, tbl, n) fn(A(off), A(off2), tbl, n, SUB38, RES0, RES1, 0)
#define VCALL(obj, slot) ((VFn)((*(void ***)(obj))[(slot) / 4]))

extern "C" void ov012_021e00d8_usa_Function(u8 *s)
{
    s32 i;
    s32 j;

    ReleaseSceneResources_021e18f4(s);
    InitializeScenePromptControls(s);
    LoadMessageBank(target_021a2760, 10);
    LoadMessageBank(target_021a2760, 11);

    switch (*(s16 *)(s + 0x296a)) {
    case 0:
    case 2:
        G32(target_020c94f4, 0x130) = 0;
        G32(target_020c94f4, 0x188) = 5;
        break;
    case 1:
        G32(target_020c94f4, 0x130) = 0;
        G32(target_020c94f4, 0x188) = 1;
        break;
    }
    G32(target_020c94f4, 0x14c) = 1;
    G32(target_020c94f4, 0x158) = 4;
    G32(target_020c94f4, 0x18c) = 2;
    G32(target_020c94f4, 0x190) = 1;
    G32(target_020c94f4, 0x194) = 3;
    if (target_021a2c24 == 1) {
        G32(target_020c94f4, 0x138) &= ~2;
    }
    ApplyDisplaySettings(target_020c94f4);
    LoadTwoResources(target_021ef1d0);
    LoadBackgroundDefault(target_021a0a6c, 0x34, target_021ef1dc, 0);
    LoadBackgroundDefault(target_021a0a6c, 0x38, target_021ef1e8, 0);
    LoadCharacterGraphicsFile(0x34, target_021ef1f4, 0, 1);
    LoadSceneCharResource(0x30, SetPrimarySceneVariant, 0, 1);
    InitCanvasSurface(A(0x2668), 0x20, 4);
    ResetBackgroundLayers(target_021a0ad0);
    SetSceneLayerParams(target_021a0b34, 3, 0);
    for (i = 0; i < 8; i++) {
        target_021a0ad0[0x10 + i * 0x14] = 1;
    }
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(target_021a0b34, 0);
    FillTilemapRange(target_021a0b48, 0);

    LoadScreenTilemap(A(0x2730), target_021ef20c, 0, 0);
    LoadScreenTilemap(A(0x2744), target_021ef21c, 0, 0);
    LoadScreenTilemap(A(0x2758), target_021ef22c, 0, 0);
    LoadScreenTilemap(A(0x276c), target_021ef23c, 0, 0);
    for (i = 0; i < 4; i++) {
        LoadScreenTilemap(A(0x2780 + i * 0x14), target_021ed170[i], 0, 0);
    }
    LoadScreenTilemap(A(0x2834), target_021ef24c, 0, 0);
    LoadScreenTilemap(A(0x2848), target_021ef25c, 0, 0);
    F32(0x24c8) = LoadAndRegisterPaletteFile(A(0x24d0), target_021ef26c, 1);
    F32(0x24cc) = LoadAndRegisterTextureFile(A(0x24d4), target_021ef278, 1);
    LoadTwoResources(target_021ef284);
    LoadCanvasCharFileWithFormat(A(0x2578), target_021ef290, 0, 0);
    LoadCanvasCharFileWithFormat(A(0x2640), target_021ef2a4, 0, 1);
    LoadScreenTilemap(A(0x27d0), target_021ef2bc, 0, 0);
    LoadScreenTilemap(A(0x27e4), target_021ef2d0, 0, 0);
    LoadScreenTilemap(A(0x27f8), target_021ef2e4, 0, 0);
    LoadScreenTilemap(A(0x280c), target_021ef2f8, 0, 0);
    LoadScreenTilemap(A(0x2820), target_021ef30c, 0, 0);

    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    LoadBgPaletteSlot(0x27, 1);

    LOAD_SET(AttachSpriteWidgetWithCallbacks, 0x2894, 0x297c, target_021ea2d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x2f4c, 0x3024, target_021ed7d0, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x35e4, 0x36bc, SetStageLayerBlendLevel, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0x399c, 0x3a74, target_021ed2d0, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0x3d54, 0x3e2c, target_021ed8d0, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x43ec, 0x44c4, target_021ed350, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0x47a4, 0x487c, target_021edcd0, 0x13);
    LOAD_SET(AttachSpriteWidgetToVector, 0x63cc, 0x64a4, ShowTransferSelectionPrompt, 0x1e);
    LOAD_SET(AttachSpriteWidgetToVector, 0x965c, 0x9734, target_021ea218, 1);
    LOAD_SET(AttachSpriteWidgetToVector, 0x8fc4, 0x909c, target_021ea3d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x997c, 0x9a54, target_021ee910, 0x23);
    LOAD_SET(AttachSpriteWidgetToVector, 0xcca4, 0xcd7c, target_021ea258, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0xd05c, 0xd134, target_021ea4d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0xd6f4, 0xd7cc, target_021ea5d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x10adc, 0x10bb4, target_021edb50, 6);
    LOAD_SET(AttachSpriteWidgetToVector, 0x11454, 0x1152c, target_021eb8d8, 0x32);
    LOAD_SET(AttachSpriteWidgetToVector, 0x15d0c, 0x15de4, target_021ea918, 9);
    LOAD_SET(AttachSpriteWidgetToVector, 0x16ad4, 0x16bac, target_021ea6d8, 9);
    LOAD_SET(AttachSpriteWidgetToVector, 0x1789c, 0x17974, target_021ed458, 3);
    LOAD_SET(AttachSpriteWidgetToVector, 0x17dc4, 0x17e9c, target_021ed518, 3);
    LOAD_SET(AttachSpriteWidgetToVector, 0x182ec, 0x183c4, target_021ed9d0, 6);
    LOAD_SET(AttachSpriteWidgetToVector, 0x18c64, 0x18d3c, target_021eab58, 0x13);
    LOAD_SET(AttachSpriteWidgetToVector, 0x1a88c, 0x1a964, target_021eb018, 0x23);

    SetWidgetHandler(A(0x2894), SUB38, G32(target_021ecd00, 0x2f8), G32(target_021ecd00, 0x2fc) - 0x70);
    SetControlOffsetX(A(0x60ec), 0x30);
    SetBgScrollY(A(0x625c), 0x30);
    SetControlOffsetX(A(0x8ce4), 0x30);
    SetBgScrollY(A(0x8e54), 0x30);
    {
        s32 v = G32(target_021cad24, 0xb30);
        if (target_021a2c24 != 0) {
            v = 2;
        }
        SetEntryAnimation(A(0x937c), 0, v);
    }
    SetControlVisibility(A(0x937c), target_021a2b66 == 0 ? 1 : 0);
    SetControlVisibility(A(0x937c), target_021a2b66 == 0 ? 1 : 0);
    SetControlVisibility(A(0x94ec), target_021a2b66 == 0 ? 1 : 0);
    SetEntryAnimation(A(0x94ec), 0, target_021a2c24);

    StartSlideInFromLeft(A(0x9734), 0x48, 8, SUB38, G32(target_021ecd00, 0x2f0), G32(target_021ecd00, 0x2f4) - 0x70);
    SetControlVisibility(A(0x63cc), 0);
    SetupScrollerNoOffset(A(0xcca4), 0x48, 8, SUB38, G32(target_021ecd00, 0x2e8), G32(target_021ecd00, 0x2ec) - 0x70);
    CloseControlIfOpen(A(0xcca4));
    SetAnimationActive(A(0xcca4), 0);
    SetupScrollerNoOffset(A(0xd05c), 0x48, 8, SUB38, G32(target_021ecd00, 0x2e0), G32(target_021ecd00, 0x2e4) - 0x70);
    CloseControlIfOpen(A(0xd05c));
    SetAnimationActive(A(0xd05c), 0);
    if (target_021a2cb0 != 0) {
        SeekControlAnimationToEnd(A(0xcca4));
        SeekControlAnimationToEnd(A(0xd05c));
    }
    SetupScrollerNoOffset(A(0xd6f4), 0x48, 8, 0, target_020bfc00[0], target_020bfc00[1]);
    if (target_021a2ca8 == 0) {
        ClearFlagAndRefresh_0200d49c(A(0xd718));
    }
    *(u8 **)A(0x99d4) = SUB38;

    for (i = 0; i < 4; i++) {
        u8 *a = A(0xed44 + i * 0x170);
        u8 *b = A(0xe784 + i * 0x170);
        u8 *c = A(0xe1c4 + i * 0x170);
        u8 *row = A(0xde64 + i * 0xd8);

        SetSpriteAnimParams(a, RES0, RES1, 0);
        SetSpriteAnimationIndex(a + 0xc8, (s16)(i + 0x89));
        F16(i * 0x170 + 0xeeb0) = 0x28;
        F16(i * 0x170 + 0xed58) = 5;
        SetSpriteAnimParams(b, RES0, RES1, 0);
        SetSpriteAnimationIndex(b + 0xc8, 0x8d);
        F16(i * 0x170 + 0xe8f0) = 0x28;
        SetSpriteAnimParams(c, RES0, RES1, 0);
        SetSpriteAnimationIndex(c + 0xc8, 0x91);
        F16(i * 0x170 + 0xe330) = 0x28;
        F16(i * 0x170 + 0xe1d8) = 5;

        for (j = 0; j < 4; j++) {
            u8 *d = A(0xf304 + i * 0x5c0 + j * 0x170);
            SetSpriteAnimParams(d, RES0, RES1, 0);
            SetSpriteAnimationIndex(d + 0xc8, (s16)(j + 0xde));
            F16(i * 0x5c0 + j * 0x170 + 0xf470) = 0x28;
            AttachChildToVector_02010eb0(row, d);
        }
        AttachChildToVector_02010eb0(row, c);
        AttachChildToVector_02010eb0(row, b);
        AttachChildToVector_02010eb0(row, a);
        for (j = 0; j < 4; j++) {
            AttachChildToVector_02010eb0(A(0xde64 + j * 0xd8), A(0xe1c4 + j * 0x170));
        }
        AttachChildToVector_02010eb0(A(0xdd8c), row);
        SetControlVisibility(A(0xdd8c), 0);
    }

    SetSpriteAnimParams(A(0x1dbb4), RES0, RES1, 0);
    SetSpriteAnimationIndex(A(0x1dc7c), 0xb9);
    F16(0x1dbc8) = 0x80;
    F16(0x1dbca) = 0x60;
    F16(0x1dd20) = 0x28;
    F32(0x1e824) = target_021cb850[0xe605];
    F16(0x183fc) = 0;
    F16(0x1856c) = 0;
    SetControlVisibility(A(0x186a4), 0);
    MoveControlToControl(A(0x18814), A(0x183c4) + F32(0x1e824) * 0x170);
    SetWidgetPositionX(A(0x18984), 0x30);
    SetControlOffsetYAndRefresh(A(0x18af4), 0x30);
    SetEntryAnimation(A(0x1800c), 0, F32(0x1e824));
    *(u16 *)A(0x1a710) = (*(u16 *)A(0x1a710) & ~0xc00) | 0xc00;
    *(u16 *)A(0x1da38) = (*(u16 *)A(0x1da38) & ~0xc00) | 0xc00;
    SetSpriteAnimParams(A(0x1dd24), RES0, RES1, 0);
    F16(0x1dd38) = 0x80;
    F16(0x1dd3a) = 0x6c;
    *(u8 **)A(0x1dd7c) = SUB38;
    SetControlVisibility(A(0x1dd24), 0);
    *(u8 **)A(0x1e46c) = SUB38;
    *A(0x1e435) = (*A(0x1e435) & ~1) | 1;

    AttachChildToVector_02010eb0(A(0x98a4), A(0x997c));
    AttachChildToVector_02010eb0(A(0x98a4), A(0xdd8c));
    AttachChildToVector_02010eb0(A(0x98a4), A(0xcca4));
    AttachChildToVector_02010eb0(A(0x98a4), A(0xd05c));
    AttachChildToVector_02010eb0(A(0x98a4), A(0xd6f4));
    AttachChildToVector_02010eb0(A(0x10a04), A(0x10adc));
    AttachChildToVector_02010eb0(A(0x10a04), A(0x11454));
    AttachChildToVector_02010eb0(A(0x10a04), A(0x15d0c));
    AttachChildToVector_02010eb0(A(0x10a04), A(0x16ad4));
    AttachChildToVector_02010eb0(A(0x38), A(0x2894));
    AttachChildToVector_02010eb0(A(0x38), A(0x2f4c));
    AttachChildToVector_02010eb0(A(0x38), A(0x35e4));
    AttachChildToVector_02010eb0(A(0x38), A(0x399c));
    AttachChildToVector_02010eb0(A(0x38), A(0x3d54));
    AttachChildToVector_02010eb0(A(0x38), A(0x43ec));
    AttachChildToVector_02010eb0(A(0x38), A(0x47a4));
    AttachChildToVector_02010eb0(A(0x38), A(0x63cc));
    AttachChildToVector_02010eb0(A(0x38), A(0x8fc4));
    AttachChildToVector_02010eb0(A(0x38), A(0x965c));
    AttachChildToVector_02010eb0(A(0x38), A(0x98a4));
    AttachChildToVector_02010eb0(A(0x38), A(0x10a04));
    AttachChildToVector_02010eb0(A(0x38), A(0x1789c));
    AttachChildToVector_02010eb0(A(0x38), A(0x1dbb4));
    AttachChildToVector_02010eb0(A(0x38), A(0x17dc4));
    AttachChildToVector_02010eb0(A(0x38), A(0x18c64));
    AttachChildToVector_02010eb0(A(0x38), A(0x1a88c));
    AttachChildToVector_02010eb0(A(0x38), A(0x182ec));
    AttachChildToVector_02010eb0(A(0x38), A(0x1dd24));
    AttachChildToVector_02010eb0(A(0x38), A(0xc84));
    AttachChildToVector_02010eb0(A(0x38), A(0x1e854));
    AttachChildToVector_02010eb0(A(0x38), A(0x19c));
    AttachChildToVector_02010eb0(A(0x38), A(0x1deb4));
    AttachChildToVector_02010eb0(A(0x38), A(0xedc));
    AttachChildToVector_02010eb0(A(0x38), A(0x1e024));
    AttachChildToVector_02010eb0(A(0x38), A(0x1e414));
    AttachChildToVector_02010eb0(A(0x38), A(0x1e4f0));

    if (CheckScriptSceneReady(A(0x1e4f0)) != 0) {
        InitSceneScriptControls(s);
        HideControlAndRefresh(A(0x1e024));
        *(u8 **)A(0x1e07c) = SUB38;
        SetSpriteAnimParams(A(0x1deb4), RES0, RES1, 0);
        VCALL(A(0x1deb4), 0x38)(A(0x1deb4), target_021ea1d8, SUB38);
        SetControlVisibility(A(0x1deb4), 0);
        *A(0x1decc) = 1;
        InitSceneScriptSpriteControl(A(0x1e4f0), RES0, RES1, 0, 0x29);
        *(u8 **)A(0x1e548) = SUB38;
        *(u8 **)A(0x1e608) = A(0x1e414);
        *(u8 **)A(0x1e60c) = A(0xedc);
        *(u8 **)A(0x1e610) = A(0x1deb4);
        *(u8 **)A(0x1e614) = A(0x1e024);
        *(u8 **)A(0x1e604) = A(0x19c);
        *(u8 **)A(0x1e600) = A(0x27e4);
        F16(0x1e5c8) = 0x260;
        F32(0x1e7d0) = G32(target_021ecd00, 0x2d8);
        F32(0x1e7d4) = G32(target_021ecd00, 0x2dc) - 0x70;
    }

    InitSceneMessageWindow(s, GetMessageString(target_021a2760, 0xb0005));
    *(u8 **)A(0x1e8ac) = SUB38;
    SetControlVisibility(A(0x1e854), 0);
    InitTempoTiming(A(0x1e838), 0);
    F32(0x1e820) = 0;
    InitCanvasSurface(A(0x2690), 8, 8);
    InitCanvasSurface(A(0x26b8), 8, 8);
    CopyTilesWithDefault2(A(0x2690), 0x18, GetSpriteTileNumber(A(0x10c7c)) << 7);
    CopyTilesWithDefault2(A(0x26b8), 0x18, (GetSpriteTileNumber(A(0x10c7c)) << 7) + 0x800);
    ApplyTextFieldBuffer(A(0x920c));
    CreateMicrogamePreviewRuntime(s);
    target_021e7318(s);
    SetCreationCapacitySprite(s, GetFreeObjectTileCount(target_021cb850));
    RefreshObjectSlotButtons(s);
    target_021e896c(s, target_021a2ca8 - 1, 0);
    DrawSongOverviewNotes(s);
    target_021e914c(s);
    SetSpriteAnimationFromGlobalOffset(s);
    if (F32(0x29ea0) != 0) {
        FreeHeapLocked(F32(0x29ea0));
        F32(0x29ea0) = 0;
    }
    LoadTwoResources(target_021ef320);
    F32(0x29ea0) = LoadFile(target_021ef328, 0);
    NNS_G2dFontInitAuto(A(0x29ea4), F32(0x29ea0));
    DrawRemappedSpriteText(A(0x1dbb4), A(0x29ea4), ClearTextFieldTerminator(target_021cb850), 0, 1, 1);
    SelectNodeEntry(A(0x2894), (s16)target_021a2cb0);
    RefreshCreationModeScreen(s);
    UpdateCreationModeWidgets(s);
    {
        u8 *obj = A(0x297c) + target_021a2cb0 * 0x174;
        VCALL(obj, 0xc)(obj, 0x1e000);
    }
    if (target_021a2c24 == 3) {
        VCALL(s, 0x40)(s);
        ResetGlobalMask1E8(s);
        SetAnimationCallback(A(0x9734), 0, target_020bfc00[0], target_020bfc00[1]);
        SeekControlAnimationToEnd(A(0x9734));
        VCALL(s, 0x38)(s);
        SeekControlAnimationToEnd(A(0x8fc4));
    }
    if (target_021a2b66 == 0) {
        CheckFileExistsWhenIdle(target_020ca010, 0x16);
        if (IsSceneEnabled() != 0) {
            StartScreenFadeOnce(target_020ca010, 0x161);
        }
    }
}
