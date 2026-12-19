/* WarioWare D.I.Y. USA ov012 021e00d8: scene initialisation (hand written). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMicrogameMaker ov012_021e00d8_usa_Function
#define AddDisplayChild target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define LoadScreenTilemap target_02009380
#define gScreens target_020c94f4
#define gMakerCallbacks target_021ecd00
#define ClearVramTile target_020085c0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define FillTilemapRange target_02008e20
#define SetSpriteAnimationIndex target_0200aa2c
#define JumpObjectMotionToEnd target_0200e360
#define gEditLock target_021a2c24
#define gMakerImporting target_021a2b66
#define gNoCallback target_020bfc00
#define SetRomDirectory target_0200136c
#define InitCanvasSurface target_01ff82f0
#define SetEntryAnimation target_02011960
#define MoveDisplayObjectSidewaysThen target_0200f388
#define gMessageBank target_021a2760
#define gMakerTab target_021a2cb0
#define gSaveWriteRecord target_021cb850
#define LoadMessageBank target_0200c2e0
#define LoadPaletteFileForTarget target_02007f08
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetSlideOutRight target_0200f520
#define SetSlideOutLeft target_0200f580
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define GetSpriteTileNumber target_0200aa84
#define CopyVramToCanvas target_01ff8898
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSubBg1 target_021a0b34
#define gMakerArtItem target_021a2ca8
#define gSound target_020ca010
#define ReleaseMakerResources target_021e18f4
#define InitializeScenePromptControls target_02035678
#define ApplyDisplaySettings target_02003e9c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadObjCharFile target_0200aff0
#define ResetBackgroundLayers target_02009b20
#define SetTilemapFormatAndSize target_02008ddc
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define AddRadioButtonArray target_02011ddc
#define SetRadioChangeHandler target_02011dbc
#define MoveLeftThen target_0200f3b4
#define JumpMotionToEnd target_0200d49c
#define PlaceDisplayObjectAt target_0200ef78
#define SetSlideInFromRight target_0200f5e0
#define SetSlideInFromLeft target_0200f67c
#define ResumeTutorialScript target_02046d6c
#define SetUpSceneBalloon target_02039d9c
#define HideMask target_02045e50
#define SetUpEventProcSprite target_02046ca8
#define GetMessageString target_0200c3cc
#define StartSceneHelpText target_02038de4
#define InitTempoTiming target_020346e8
#define DrawWorkCreationTitle target_02037518
#define DrawGameStartPictures target_021e7014
#define DrawMakerObjectIcons target_021e7318
#define GetFreeObjectTileCount target_0203135c
#define ShowArtCapacityDigits target_021e87d4
#define RefreshMakerArtButtons target_021e8460
#define LayoutMakerAnimationPreviews target_021e896c
#define DrawSongOverviewNotes target_021e8c5c
#define UpdateSongOverviewMarks target_021e914c
#define ShowMakerItemIcon target_021e7c48
#define FreeHeapLocked target_0200274c
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define GetGameCommand target_020315e4
#define DrawRemappedSpriteText target_02039bd8
#define SelectRadioButton target_02011cc8
#define RefreshCreationModeScreen target_021e9884
#define ApplyMakerReadOnly target_021e9768
#define HideHelpTextLayer target_02038dd0
#define PlayMotionWithCallback target_0200ee5c
#define LoadScreenSoundGroup target_0200604c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlayMusicOnce target_02005f30
#define str_Menu_GTH target_021ef1d0
#define str_GTHB_NCLR target_021ef1dc
#define str_GTHO_NCLR target_021ef1e8
#define str_GTHB_NCGR_P target_021ef1f4
#define str_GTHO_NCGR_P target_021ef200
#define gMainBg1 target_021a0ae4
#define str_GTHCanvas_NSCR target_021ef20c
#define str_GTHCanvas1_NSCR target_021ef21c
#define str_GTHBack0_NSCR target_021ef22c
#define str_GTHBack3_NSCR target_021ef23c
#define SetUpMicrogameMaker_data_021ed170 target_021ed170
#define str_GTHBack1_NSCR target_021ef24c
#define str_GTHBack2_NSCR target_021ef25c
#define str_GTH_NCER_P target_021ef26c
#define str_GTH_NANR_P target_021ef278
#define str_Menu_Misc_ov012 target_021ef284
#define str_MBaseBWindow0_NCGR_ov012 target_021ef290
#define str_MBaseOCanvasBg_NCGR_P_ov012 target_021ef2a4
#define str_MBaseWindow0_NSCR_ov012 target_021ef2bc
#define str_MBaseWindow1_NSCR_ov012 target_021ef2d0
#define str_MBaseWindow2_NSCR_ov012 target_021ef2e4
#define str_MBasePoint0_NSCR_ov012 target_021ef2f8
#define str_MBasePoint1_NSCR_ov012 target_021ef30c
#define SetUpMicrogameMaker_data_021ea2d8 target_021ea2d8
#define SetUpMicrogameMaker_data_021ea218 target_021ea218
#define SetUpMicrogameMaker_data_021ea3d8 target_021ea3d8
#define SetUpMicrogameMaker_data_021ea258 target_021ea258
#define SetUpMicrogameMaker_data_021ea4d8 target_021ea4d8
#define SetUpMicrogameMaker_data_021ea5d8 target_021ea5d8
#define SetUpMicrogameMaker_data_021eb8d8 target_021eb8d8
#define SetUpMicrogameMaker_data_021ea918 target_021ea918
#define SetUpMicrogameMaker_data_021ea6d8 target_021ea6d8
#define SetUpMicrogameMaker_data_021eab58 target_021eab58
#define SetUpMicrogameMaker_data_021eb018 target_021eb018
#define gSaveManagerHigh target_021cad24
#define SetUpMicrogameMaker_data_021ea1d8 target_021ea1d8
#define str_Common_ov012 target_021ef320
#define str_OrderFont16_NFTR_ov012 target_021ef328
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(...);

extern "C" {
void ReleaseMakerResources(...);
void InitializeScenePromptControls(...);
void LoadMessageBank(...);
void ApplyDisplaySettings(...);
void SetRomDirectory(...);
void LoadPaletteFileForTarget(...);
void LoadCharacterGraphicsFile(...);
void LoadObjCharFile(...);
void InitCanvasSurface(...);
void ResetBackgroundLayers(...);
void SetTilemapFormatAndSize(...);
void FillTilemapRange(...);
void LoadScreenTilemap(...);
s32 LoadCellBankFile(...);
s32 LoadAnimationBankFile(...);
void LoadCanvasCharFileWithFormat(...);
void ClearVramTile(...);
void AddRadioButtonArray(...);
void AttachSpriteWidgetToVector(...);
void SetRadioChangeHandler(...);
void SetSlideOutRight(...);
void SetSlideOutLeft(...);
void SetEntryAnimation(...);
void SetControlVisibility(...);
void MoveLeftThen(...);
void MoveDisplayObjectSidewaysThen(...);
void JumpObjectMotionToForwardEnd(...);
void SetMotionReverse(...);
void JumpObjectMotionToEnd(...);
void JumpMotionToEnd(...);
void SetSpriteAnimParams(...);
void SetSpriteAnimationIndex(...);
void AddDisplayChild(...);
void PlaceDisplayObjectAt(...);
void SetSlideInFromRight(...);
void SetSlideInFromLeft(...);
s32 ResumeTutorialScript(...);
void SetUpSceneBalloon(...);
void HideMask(...);
void SetUpEventProcSprite(...);
s32 GetMessageString(...);
void StartSceneHelpText(...);
void InitTempoTiming(...);
s32 GetSpriteTileNumber(...);
void CopyVramToCanvas(...);
void DrawWorkCreationTitle(...);
void DrawGameStartPictures(...);
void DrawMakerObjectIcons(...);
s32 GetFreeObjectTileCount(...);
void ShowArtCapacityDigits(...);
void RefreshMakerArtButtons(...);
void LayoutMakerAnimationPreviews(...);
void DrawSongOverviewNotes(...);
void UpdateSongOverviewMarks(...);
void ShowMakerItemIcon(...);
void FreeHeapLocked(...);
s32 LoadFile(...);
void NNS_G2dFontInitAuto(...);
s32 GetGameCommand(...);
void DrawRemappedSpriteText(...);
void SelectRadioButton(...);
void RefreshCreationModeScreen(...);
void ApplyMakerReadOnly(...);
void HideHelpTextLayer(...);
void PlayMotionWithCallback(...);
void LoadScreenSoundGroup(...);
s32 IsSaveFlag2ClearOrEditLocked(...);
void PlayMusicOnce(...);

extern u8 gMessageBank[];
extern u8 gScreens[];
extern s32 gEditLock;
extern u8 str_Menu_GTH[];
extern u8 gPalettes[];
extern u8 str_GTHB_NCLR[];
extern u8 str_GTHO_NCLR[];
extern u8 str_GTHB_NCGR_P[];
extern u8 str_GTHO_NCGR_P[];
extern u8 gBgLayers[];
extern u8 gSubBg1[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 str_GTHCanvas_NSCR[];
extern u8 str_GTHCanvas1_NSCR[];
extern u8 str_GTHBack0_NSCR[];
extern u8 str_GTHBack3_NSCR[];
extern void *SetUpMicrogameMaker_data_021ed170[];
extern u8 str_GTHBack1_NSCR[];
extern u8 str_GTHBack2_NSCR[];
extern u8 str_GTH_NCER_P[];
extern u8 str_GTH_NANR_P[];
extern u8 str_Menu_Misc_ov012[];
extern u8 str_MBaseBWindow0_NCGR_ov012[];
extern u8 str_MBaseOCanvasBg_NCGR_P_ov012[];
extern u8 str_MBaseWindow0_NSCR_ov012[];
extern u8 str_MBaseWindow1_NSCR_ov012[];
extern u8 str_MBaseWindow2_NSCR_ov012[];
extern u8 str_MBasePoint0_NSCR_ov012[];
extern u8 str_MBasePoint1_NSCR_ov012[];
extern u8 SetUpMicrogameMaker_data_021ea2d8[];
extern u8 target_021ed7d0[];
extern u8 target_021ed250[];
extern u8 target_021ed2d0[];
extern u8 target_021ed8d0[];
extern u8 target_021ed350[];
extern u8 target_021edcd0[];
extern u8 target_021ee190[];
extern u8 SetUpMicrogameMaker_data_021ea218[];
extern u8 SetUpMicrogameMaker_data_021ea3d8[];
extern u8 target_021ee910[];
extern u8 SetUpMicrogameMaker_data_021ea258[];
extern u8 SetUpMicrogameMaker_data_021ea4d8[];
extern u8 SetUpMicrogameMaker_data_021ea5d8[];
extern u8 target_021edb50[];
extern u8 SetUpMicrogameMaker_data_021eb8d8[];
extern u8 SetUpMicrogameMaker_data_021ea918[];
extern u8 SetUpMicrogameMaker_data_021ea6d8[];
extern u8 target_021ed458[];
extern u8 target_021ed518[];
extern u8 target_021ed9d0[];
extern u8 SetUpMicrogameMaker_data_021eab58[];
extern u8 SetUpMicrogameMaker_data_021eb018[];
extern u8 gMakerCallbacks[];
extern u8 gSaveManagerHigh[];
extern u8 gMakerImporting;
extern s32 gMakerTab;
extern s32 gNoCallback[];
extern s32 gMakerArtItem;
extern u8 *gSaveWriteRecord;
extern u8 SetUpMicrogameMaker_data_021ea1d8[];
extern u8 str_Common_ov012[];
extern u8 str_OrderFont16_NFTR_ov012[];
extern u8 gSound[];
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

/* Builds the game maker's home screen: loads the pictures and messages of
 * both screens, attaches the lists of the four tabs (art, music, assembly,
 * info) to their layout tables and shows the tab the player was on. */
extern "C" void SetUpMicrogameMaker(u8 *s)
{
    s32 i;
    s32 j;

    ReleaseMakerResources(s);
    InitializeScenePromptControls(s);
    LoadMessageBank(gMessageBank, 10);
    LoadMessageBank(gMessageBank, 11);

    switch (*(s16 *)(s + 0x296a)) {
    case 0:
    case 2:
        G32(gScreens, 0x130) = 0;
        G32(gScreens, 0x188) = 5;
        break;
    case 1:
        G32(gScreens, 0x130) = 0;
        G32(gScreens, 0x188) = 1;
        break;
    }
    G32(gScreens, 0x14c) = 1;
    G32(gScreens, 0x158) = 4;
    G32(gScreens, 0x18c) = 2;
    G32(gScreens, 0x190) = 1;
    G32(gScreens, 0x194) = 3;
    if (gEditLock == 1) {
        G32(gScreens, 0x138) &= ~2;
    }
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(str_Menu_GTH);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_GTHB_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x38, str_GTHO_NCLR, 0);
    LoadCharacterGraphicsFile(0x34, str_GTHB_NCGR_P, 0, 1);
    LoadObjCharFile(0x30, str_GTHO_NCGR_P, 0, 1);
    InitCanvasSurface(A(0x2668), 0x20, 4);
    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(gSubBg1, 3, 0);
    for (i = 0; i < 8; i++) {
        gBgLayers[0x10 + i * 0x14] = 1;
    }
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);

    LoadScreenTilemap(A(0x2730), str_GTHCanvas_NSCR, 0, 0);
    LoadScreenTilemap(A(0x2744), str_GTHCanvas1_NSCR, 0, 0);
    LoadScreenTilemap(A(0x2758), str_GTHBack0_NSCR, 0, 0);
    LoadScreenTilemap(A(0x276c), str_GTHBack3_NSCR, 0, 0);
    for (i = 0; i < 4; i++) {
        LoadScreenTilemap(A(0x2780 + i * 0x14), SetUpMicrogameMaker_data_021ed170[i], 0, 0);
    }
    LoadScreenTilemap(A(0x2834), str_GTHBack1_NSCR, 0, 0);
    LoadScreenTilemap(A(0x2848), str_GTHBack2_NSCR, 0, 0);
    F32(0x24c8) = LoadCellBankFile(A(0x24d0), str_GTH_NCER_P, 1);
    F32(0x24cc) = LoadAnimationBankFile(A(0x24d4), str_GTH_NANR_P, 1);
    SetRomDirectory(str_Menu_Misc_ov012);
    LoadCanvasCharFileWithFormat(A(0x2578), str_MBaseBWindow0_NCGR_ov012, 0, 0);
    LoadCanvasCharFileWithFormat(A(0x2640), str_MBaseOCanvasBg_NCGR_P_ov012, 0, 1);
    LoadScreenTilemap(A(0x27d0), str_MBaseWindow0_NSCR_ov012, 0, 0);
    LoadScreenTilemap(A(0x27e4), str_MBaseWindow1_NSCR_ov012, 0, 0);
    LoadScreenTilemap(A(0x27f8), str_MBaseWindow2_NSCR_ov012, 0, 0);
    LoadScreenTilemap(A(0x280c), str_MBasePoint0_NSCR_ov012, 0, 0);
    LoadScreenTilemap(A(0x2820), str_MBasePoint1_NSCR_ov012, 0, 0);

    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);
    ClearVramTile(0x16, 0);
    ClearVramTile(0x17, 0);
    ClearVramTile(0x24, 0);
    ClearVramTile(0x25, 0);
    ClearVramTile(0x26, 0);
    ClearVramTile(0x27, 0);
    ClearVramTile(0x27, 1);

    LOAD_SET(AddRadioButtonArray, 0x2894, 0x297c, SetUpMicrogameMaker_data_021ea2d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x2f4c, 0x3024, target_021ed7d0, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x35e4, 0x36bc, target_021ed250, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0x399c, 0x3a74, target_021ed2d0, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0x3d54, 0x3e2c, target_021ed8d0, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x43ec, 0x44c4, target_021ed350, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0x47a4, 0x487c, target_021edcd0, 0x13);
    LOAD_SET(AttachSpriteWidgetToVector, 0x63cc, 0x64a4, target_021ee190, 0x1e);
    LOAD_SET(AttachSpriteWidgetToVector, 0x965c, 0x9734, SetUpMicrogameMaker_data_021ea218, 1);
    LOAD_SET(AttachSpriteWidgetToVector, 0x8fc4, 0x909c, SetUpMicrogameMaker_data_021ea3d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x997c, 0x9a54, target_021ee910, 0x23);
    LOAD_SET(AttachSpriteWidgetToVector, 0xcca4, 0xcd7c, SetUpMicrogameMaker_data_021ea258, 2);
    LOAD_SET(AttachSpriteWidgetToVector, 0xd05c, 0xd134, SetUpMicrogameMaker_data_021ea4d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0xd6f4, 0xd7cc, SetUpMicrogameMaker_data_021ea5d8, 4);
    LOAD_SET(AttachSpriteWidgetToVector, 0x10adc, 0x10bb4, target_021edb50, 6);
    LOAD_SET(AttachSpriteWidgetToVector, 0x11454, 0x1152c, SetUpMicrogameMaker_data_021eb8d8, 0x32);
    LOAD_SET(AttachSpriteWidgetToVector, 0x15d0c, 0x15de4, SetUpMicrogameMaker_data_021ea918, 9);
    LOAD_SET(AttachSpriteWidgetToVector, 0x16ad4, 0x16bac, SetUpMicrogameMaker_data_021ea6d8, 9);
    LOAD_SET(AttachSpriteWidgetToVector, 0x1789c, 0x17974, target_021ed458, 3);
    LOAD_SET(AttachSpriteWidgetToVector, 0x17dc4, 0x17e9c, target_021ed518, 3);
    LOAD_SET(AttachSpriteWidgetToVector, 0x182ec, 0x183c4, target_021ed9d0, 6);
    LOAD_SET(AttachSpriteWidgetToVector, 0x18c64, 0x18d3c, SetUpMicrogameMaker_data_021eab58, 0x13);
    LOAD_SET(AttachSpriteWidgetToVector, 0x1a88c, 0x1a964, SetUpMicrogameMaker_data_021eb018, 0x23);

    SetRadioChangeHandler(A(0x2894), SUB38, G32(gMakerCallbacks, 0x2f8), G32(gMakerCallbacks, 0x2fc) - 0x70);
    SetSlideOutRight(A(0x60ec), 0x30);
    SetSlideOutLeft(A(0x625c), 0x30);
    SetSlideOutRight(A(0x8ce4), 0x30);
    SetSlideOutLeft(A(0x8e54), 0x30);
    {
        s32 v = G32(gSaveManagerHigh, 0xb30);
        if (gEditLock != 0) {
            v = 2;
        }
        SetEntryAnimation(A(0x937c), 0, v);
    }
    SetControlVisibility(A(0x937c), gMakerImporting == 0 ? 1 : 0);
    SetControlVisibility(A(0x937c), gMakerImporting == 0 ? 1 : 0);
    SetControlVisibility(A(0x94ec), gMakerImporting == 0 ? 1 : 0);
    SetEntryAnimation(A(0x94ec), 0, gEditLock);

    MoveLeftThen(A(0x9734), 0x48, 8, SUB38, G32(gMakerCallbacks, 0x2f0), G32(gMakerCallbacks, 0x2f4) - 0x70);
    SetControlVisibility(A(0x63cc), 0);
    MoveDisplayObjectSidewaysThen(A(0xcca4), 0x48, 8, SUB38, G32(gMakerCallbacks, 0x2e8), G32(gMakerCallbacks, 0x2ec) - 0x70);
    JumpObjectMotionToForwardEnd(A(0xcca4));
    SetMotionReverse(A(0xcca4), 0);
    MoveDisplayObjectSidewaysThen(A(0xd05c), 0x48, 8, SUB38, G32(gMakerCallbacks, 0x2e0), G32(gMakerCallbacks, 0x2e4) - 0x70);
    JumpObjectMotionToForwardEnd(A(0xd05c));
    SetMotionReverse(A(0xd05c), 0);
    if (gMakerTab != 0) {
        JumpObjectMotionToEnd(A(0xcca4));
        JumpObjectMotionToEnd(A(0xd05c));
    }
    MoveDisplayObjectSidewaysThen(A(0xd6f4), 0x48, 8, 0, gNoCallback[0], gNoCallback[1]);
    if (gMakerArtItem == 0) {
        JumpMotionToEnd(A(0xd718));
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
            AddDisplayChild(row, d);
        }
        AddDisplayChild(row, c);
        AddDisplayChild(row, b);
        AddDisplayChild(row, a);
        for (j = 0; j < 4; j++) {
            AddDisplayChild(A(0xde64 + j * 0xd8), A(0xe1c4 + j * 0x170));
        }
        AddDisplayChild(A(0xdd8c), row);
        SetControlVisibility(A(0xdd8c), 0);
    }

    SetSpriteAnimParams(A(0x1dbb4), RES0, RES1, 0);
    SetSpriteAnimationIndex(A(0x1dc7c), 0xb9);
    F16(0x1dbc8) = 0x80;
    F16(0x1dbca) = 0x60;
    F16(0x1dd20) = 0x28;
    F32(0x1e824) = gSaveWriteRecord[0xe605];
    F16(0x183fc) = 0;
    F16(0x1856c) = 0;
    SetControlVisibility(A(0x186a4), 0);
    PlaceDisplayObjectAt(A(0x18814), A(0x183c4) + F32(0x1e824) * 0x170);
    SetSlideInFromRight(A(0x18984), 0x30);
    SetSlideInFromLeft(A(0x18af4), 0x30);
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

    AddDisplayChild(A(0x98a4), A(0x997c));
    AddDisplayChild(A(0x98a4), A(0xdd8c));
    AddDisplayChild(A(0x98a4), A(0xcca4));
    AddDisplayChild(A(0x98a4), A(0xd05c));
    AddDisplayChild(A(0x98a4), A(0xd6f4));
    AddDisplayChild(A(0x10a04), A(0x10adc));
    AddDisplayChild(A(0x10a04), A(0x11454));
    AddDisplayChild(A(0x10a04), A(0x15d0c));
    AddDisplayChild(A(0x10a04), A(0x16ad4));
    AddDisplayChild(A(0x38), A(0x2894));
    AddDisplayChild(A(0x38), A(0x2f4c));
    AddDisplayChild(A(0x38), A(0x35e4));
    AddDisplayChild(A(0x38), A(0x399c));
    AddDisplayChild(A(0x38), A(0x3d54));
    AddDisplayChild(A(0x38), A(0x43ec));
    AddDisplayChild(A(0x38), A(0x47a4));
    AddDisplayChild(A(0x38), A(0x63cc));
    AddDisplayChild(A(0x38), A(0x8fc4));
    AddDisplayChild(A(0x38), A(0x965c));
    AddDisplayChild(A(0x38), A(0x98a4));
    AddDisplayChild(A(0x38), A(0x10a04));
    AddDisplayChild(A(0x38), A(0x1789c));
    AddDisplayChild(A(0x38), A(0x1dbb4));
    AddDisplayChild(A(0x38), A(0x17dc4));
    AddDisplayChild(A(0x38), A(0x18c64));
    AddDisplayChild(A(0x38), A(0x1a88c));
    AddDisplayChild(A(0x38), A(0x182ec));
    AddDisplayChild(A(0x38), A(0x1dd24));
    AddDisplayChild(A(0x38), A(0xc84));
    AddDisplayChild(A(0x38), A(0x1e854));
    AddDisplayChild(A(0x38), A(0x19c));
    AddDisplayChild(A(0x38), A(0x1deb4));
    AddDisplayChild(A(0x38), A(0xedc));
    AddDisplayChild(A(0x38), A(0x1e024));
    AddDisplayChild(A(0x38), A(0x1e414));
    AddDisplayChild(A(0x38), A(0x1e4f0));

    if (ResumeTutorialScript(A(0x1e4f0)) != 0) {
        SetUpSceneBalloon(s);
        HideMask(A(0x1e024));
        *(u8 **)A(0x1e07c) = SUB38;
        SetSpriteAnimParams(A(0x1deb4), RES0, RES1, 0);
        VCALL(A(0x1deb4), 0x38)(A(0x1deb4), SetUpMicrogameMaker_data_021ea1d8, SUB38);
        SetControlVisibility(A(0x1deb4), 0);
        *A(0x1decc) = 1;
        SetUpEventProcSprite(A(0x1e4f0), RES0, RES1, 0, 0x29);
        *(u8 **)A(0x1e548) = SUB38;
        *(u8 **)A(0x1e608) = A(0x1e414);
        *(u8 **)A(0x1e60c) = A(0xedc);
        *(u8 **)A(0x1e610) = A(0x1deb4);
        *(u8 **)A(0x1e614) = A(0x1e024);
        *(u8 **)A(0x1e604) = A(0x19c);
        *(u8 **)A(0x1e600) = A(0x27e4);
        F16(0x1e5c8) = 0x260;
        F32(0x1e7d0) = G32(gMakerCallbacks, 0x2d8);
        F32(0x1e7d4) = G32(gMakerCallbacks, 0x2dc) - 0x70;
    }

    StartSceneHelpText(s, GetMessageString(gMessageBank, 0xb0005));
    *(u8 **)A(0x1e8ac) = SUB38;
    SetControlVisibility(A(0x1e854), 0);
    InitTempoTiming(A(0x1e838), 0);
    F32(0x1e820) = 0;
    InitCanvasSurface(A(0x2690), 8, 8);
    InitCanvasSurface(A(0x26b8), 8, 8);
    CopyVramToCanvas(A(0x2690), 0x18, GetSpriteTileNumber(A(0x10c7c)) << 7);
    CopyVramToCanvas(A(0x26b8), 0x18, (GetSpriteTileNumber(A(0x10c7c)) << 7) + 0x800);
    DrawWorkCreationTitle(A(0x920c));
    DrawGameStartPictures(s);
    DrawMakerObjectIcons(s);
    ShowArtCapacityDigits(s, GetFreeObjectTileCount(gSaveWriteRecord));
    RefreshMakerArtButtons(s);
    LayoutMakerAnimationPreviews(s, gMakerArtItem - 1, 0);
    DrawSongOverviewNotes(s);
    UpdateSongOverviewMarks(s);
    ShowMakerItemIcon(s);
    if (F32(0x29ea0) != 0) {
        FreeHeapLocked(F32(0x29ea0));
        F32(0x29ea0) = 0;
    }
    SetRomDirectory(str_Common_ov012);
    F32(0x29ea0) = LoadFile(str_OrderFont16_NFTR_ov012, 0);
    NNS_G2dFontInitAuto(A(0x29ea4), F32(0x29ea0));
    DrawRemappedSpriteText(A(0x1dbb4), A(0x29ea4), GetGameCommand(gSaveWriteRecord), 0, 1, 1);
    SelectRadioButton(A(0x2894), (s16)gMakerTab);
    RefreshCreationModeScreen(s);
    ApplyMakerReadOnly(s);
    {
        u8 *obj = A(0x297c) + gMakerTab * 0x174;
        VCALL(obj, 0xc)(obj, 0x1e000);
    }
    if (gEditLock == 3) {
        VCALL(s, 0x40)(s);
        HideHelpTextLayer(s);
        PlayMotionWithCallback(A(0x9734), 0, gNoCallback[0], gNoCallback[1]);
        JumpObjectMotionToEnd(A(0x9734));
        VCALL(s, 0x38)(s);
        JumpObjectMotionToEnd(A(0x8fc4));
    }
    if (gMakerImporting == 0) {
        LoadScreenSoundGroup(gSound, 0x16);
        if (IsSaveFlag2ClearOrEditLocked() != 0) {
            PlayMusicOnce(gSound, 0x161);
        }
    }
}
