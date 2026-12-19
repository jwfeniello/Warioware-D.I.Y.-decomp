/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpComicHome ov014_021defd8_usa_Function
#define AddDisplayChild target_02010eb0
#define ClearVramTile target_020085c0
#define AttachSpriteWidgetToVector target_020114b0
#define gBgLayers target_021a0ad0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
#define str_MTHB_NCGR_P target_021e3980
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define InitCanvasSurface target_01ff82f0
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadMessageBank target_0200c2e0
#define SetSpriteAnimParams target_020118bc
#define gNoCallback target_020bfc00
#define gSound target_020ca010
#define gPalettes target_021a0a6c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlayMusicOnce target_02005f30
#define LoadScreenSoundGroup target_0200604c
#define AllocateTilemapCells target_02008d08
#define ResetBackgroundLayers target_02009b20
#define ClearAllBgLayers target_02009b8c
#define LoadObjCharFile target_0200aff0
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define GetMessageString target_0200c3cc
#define JumpObjectMotionToEnd target_0200e360
#define PlayMotionWithCallback target_0200ee5c
#define MoveLeftThen target_0200f3b4
#define SelectRadioButton target_02011cc8
#define SetRadioChangeHandler target_02011dbc
#define AddRadioButtonArray target_02011ddc
#define InitializeScenePromptControls target_02035678
#define HideHelpTextLayer target_02038dd0
#define StartSceneHelpText target_02038de4
#define SetUpSceneBalloon target_02039d9c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define LoadKeyboard target_0203ac8c
#define HideMask target_02045e50
#define SetUpEventProcSprite target_02046ca8
#define ResumeTutorialScript target_02046d6c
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
#define SetUpComicHome_data_021e273c target_021e273c
#define SetUpComicHome_data_021e277c target_021e277c
#define SetUpComicHome_data_021e27bc target_021e27bc
#define SetUpComicHome_data_021e283c target_021e283c
#define gComicHomeCallbacks target_021e2c00
#define SetUpComicHome_data_021e2c98 target_021e2c98
#define str_Menu_MTH target_021e395c
#define str_MTHB_NCLR target_021e3968
#define str_MTHO_NCLR target_021e3974
#define str_MTHO_NCGR_P target_021e398c
#define str_MTHCanvas_NSCR target_021e3998
#define str_MTH_NCER target_021e39a8
#define str_MTH_NANR target_021e39b4
#define str_Menu_Misc_ov014 target_021e39c0
#define str_MBaseBWindow0_NCGR_ov014 target_021e39cc
#define str_MBaseWindow1_NSCR_ov014 target_021e39e0
#define str_MBaseWindow2_NSCR_ov014 target_021e39f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 InitCanvasSurface(...);
s32 LoadCanvasCharFileWithFormat(...);
s32 SetRomDirectory(...);
s32 ResetScreenSettings(...);
s32 ApplyDisplaySettings(...);
s32 PlayMusicOnce(...);
s32 LoadScreenSoundGroup(...);
s32 LoadPaletteFileForTarget(...);
s32 ClearVramTile(...);
s32 LoadCharacterGraphicsFile(...);
s32 AllocateTilemapCells(...);
s32 LoadScreenTilemap(...);
s32 ResetBackgroundLayers(...);
s32 ClearAllBgLayers(...);
s32 SetSpriteAnimationIndex(...);
s32 LoadObjCharFile(...);
s32 LoadCellBankFile(...);
s32 LoadAnimationBankFile(...);
s32 LoadMessageBank(...);
s32 GetMessageString(...);
s32 JumpObjectMotionToEnd(...);
s32 SetControlVisibility(...);
s32 PlayMotionWithCallback(...);
s32 MoveLeftThen(...);
s32 AddDisplayChild(...);
s32 AttachSpriteWidgetToVector(...);
s32 SetSpriteAnimParams(...);
s32 SetEntryAnimation(...);
s32 SelectRadioButton(...);
s32 SetRadioChangeHandler(...);
s32 AddRadioButtonArray(...);
s32 InitializeScenePromptControls(...);
s32 HideHelpTextLayer(...);
s32 StartSceneHelpText(...);
s32 SetUpSceneBalloon(...);
s32 IsSaveFlag2ClearOrEditLocked(...);
s32 LoadKeyboard(...);
s32 HideMask(...);
s32 SetUpEventProcSprite(...);
s32 ResumeTutorialScript(...);
s32 ReleaseComicHomeResources(...);
s32 ShowComicHomeTab(...);
s32 ChooseComicPanel(...);
s32 DrawComicTitle(...);
s32 DrawComicPanelThumbnails(...);

extern u8 gNoCallback[];
extern u8 gScreens[];
extern u8 gSound[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 gSubBg1[];
extern u8 gMessageBank[];
extern s32 gComicHomeTab;
extern s32 gComicGuidePose;
extern s32 gEditLock;
extern s32 gComicSelectedPanel;
extern u8 gSaveManagerHigh[];
extern u8 SetUpComicHome_data_021e273c[];
extern u8 SetUpComicHome_data_021e277c[];
extern u8 SetUpComicHome_data_021e27bc[];
extern u8 SetUpComicHome_data_021e283c[];
extern u8 gComicHomeCallbacks[];
extern u32 SetUpComicHome_data_021e2c98[];
extern u8 target_021e2e9c[];
extern u8 target_021e2f1c[];
extern u8 target_021e2f9c[];
extern u8 target_021e30a4[];
extern u8 target_021e335c[];
extern u8 target_021e345c[];
extern u8 target_021e369c[];
extern u8 str_Menu_MTH[];
extern u8 str_MTHB_NCLR[];
extern u8 str_MTHO_NCLR[];
extern u8 str_MTHB_NCGR_P[];
extern u8 str_MTHO_NCGR_P[];
extern u8 str_MTHCanvas_NSCR[];
extern u8 str_MTH_NCER[];
extern u8 str_MTH_NANR[];
extern u8 str_Menu_Misc_ov014[];
extern u8 str_MBaseBWindow0_NCGR_ov014[];
extern u8 str_MBaseWindow1_NSCR_ov014[];
extern u8 str_MBaseWindow2_NSCR_ov014[];
}

typedef void (*VFunc2)(void *, void *, void *);
typedef void (*VFunc0)(void *);

#define W(o) (*(u32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
#define BASE (p != 0 ? p + 0x38 : (u8 *)0)

/* Builds the comic maker's home screen: loads the pictures and messages of
 * both screens, attaches its lists and sprites to their layout tables and
 * draws the thumbnails of the comic's panels. */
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
    SetRomDirectory(str_Menu_MTH);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_MTHB_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x38, str_MTHO_NCLR, 0);
    LoadCharacterGraphicsFile(0x14, str_MTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x16, str_MTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x24, str_MTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_MTHB_NCGR_P, 0, 1);
    LoadObjCharFile(0x30, str_MTHO_NCGR_P, 0, 1);
    InitCanvasSurface(p + 0x2500, 0x18, 0x10);
    H(0x2514) = 0;
    for (i = 0; i < 4; i++) {
        InitCanvasSurface(p + 0x2528 + i * 0x28, 8, 8);
        H(0x253c + i * 0x28) = 0;
    }
    ResetBackgroundLayers(gBgLayers);
    AllocateTilemapCells(gSubBg1, 3);
    ClearAllBgLayers(gBgLayers);
    gBgLayers[0x60] = 1;
    gBgLayers[0x74] = 1;
    gBgLayers[0x9c] = 1;
    gBgLayers[0x10] = 1;
    gBgLayers[0x24] = 1;
    gBgLayers[0x38] = 1;
    LoadScreenTilemap(p + 0x25c8, str_MTHCanvas_NSCR, 0, 0);
    for (i = 0; i < 2; i++) {
        LoadScreenTilemap(p + 0x25dc + i * 0x14, SetUpComicHome_data_021e2c98[i], 0, 0);
    }
    W(0x24c8) = LoadCellBankFile(p + 0x24d0, str_MTH_NCER, 0);
    W(0x24cc) = LoadAnimationBankFile(p + 0x24d4, str_MTH_NANR, 0);
    SetRomDirectory(str_Menu_Misc_ov014);
    LoadCanvasCharFileWithFormat(p + 0x24d8, str_MBaseBWindow0_NCGR_ov014, 0, 0);
    LoadScreenTilemap(p + 0x2604, str_MBaseWindow1_NSCR_ov014, 0, 0);
    LoadScreenTilemap(p + 0x2618, str_MBaseWindow2_NSCR_ov014, 0, 0);
    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);
    ClearVramTile(0x16, 0);
    ClearVramTile(0x17, 0);
    ClearVramTile(0x24, 0);
    ClearVramTile(0x25, 0);
    ClearVramTile(0x26, 0);
    ClearVramTile(0x27, 0);
    ClearVramTile(0x27, 1);

    AttachSpriteWidgetToVector(p + 0x5f54, p + 0x602c, SetUpComicHome_data_021e283c, 4, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x5fac) = (u32)BASE;
    SetEntryAnimation(p + 0x647c, 0, gEditLock);
    v = gEditLock;
    if (v == 0 || v == 4) {
        SetEntryAnimation(p + 0x630c, 0, *(u32 *)(gSaveManagerHigh + 0xb38));
    } else {
        SetEntryAnimation(p + 0x630c, 0, 2);
    }
    AttachSpriteWidgetToVector(p + 0x65ec, p + 0x66c4, SetUpComicHome_data_021e273c, 1, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x6644) = (u32)BASE;
    t = gComicHomeCallbacks;
    MoveLeftThen(p + 0x66c4, 0x48, 8, BASE, *(u32 *)(t + 0x188), *(s32 *)(t + 0x18c) - 0x70);
    SetSpriteAnimationIndex(p + 0x678c, (s16)(gComicGuidePose + 0x4b));
    AddRadioButtonArray(p + 0x262c, p + 0x2714, SetUpComicHome_data_021e27bc, 2, BASE, W(0x24d0), W(0x24d4), 0);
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
    AddDisplayChild(p + 0x38, p + 0x262c);
    AddDisplayChild(p + 0x38, p + 0x29fc);
    AddDisplayChild(p + 0x38, p + 0x3094);
    AddDisplayChild(p + 0x38, p + 0x344c);
    AddDisplayChild(p + 0x38, p + 0x3974);
    AddDisplayChild(p + 0x38, p + 0x3d2c);
    AddDisplayChild(p + 0x38, p + 0x4af4);
    AddDisplayChild(p + 0x38, p + 0x4eac);
    AddDisplayChild(p + 0x38, p + 0x65ec);
    AddDisplayChild(p + 0x38, p + 0x5f54);
    AddDisplayChild(p + 0x38, p + 0x6834);
    AddDisplayChild(p + 0x38, p + 0xc84);
    AddDisplayChild(p + 0x38, p + 0x7318);
    AddDisplayChild(p + 0x38, p + 0x19c);
    AddDisplayChild(p + 0x38, p + 0x6aa0);
    AddDisplayChild(p + 0x38, p + 0xedc);
    AddDisplayChild(p + 0x38, p + 0x6c10);
    AddDisplayChild(p + 0x38, p + 0x69c4);
    AddDisplayChild(p + 0x38, p + 0x7000);

    if (ResumeTutorialScript(p + 0x7000)) {
        SetUpSceneBalloon(p);
        HideMask(p + 0x6c10);
        W(0x6c68) = (u32)BASE;
        SetSpriteAnimParams(p + 0x6aa0, W(0x24d0), W(0x24d4), 0);
        obj = p + 0x6aa0;
        ((VFunc2)(*(u32 *)(*(u32 *)obj + 0x38)))(obj, SetUpComicHome_data_021e277c, BASE);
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
    StartSceneHelpText(p, GetMessageString(gMessageBank, 0x1b0001));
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
    SetRadioChangeHandler(p + 0x262c, BASE, *(u32 *)(t + 0x180), *(s32 *)(t + 0x184) - 0x70);
    SelectRadioButton(p + 0x262c, (s16)gComicHomeTab);
    DrawComicTitle(p);
    DrawComicPanelThumbnails(p);
    ChooseComicPanel(p, gComicSelectedPanel);
    ShowComicHomeTab(p);
    if (gEditLock == 3) {
        ((VFunc0)(*(u32 *)(*(u32 *)p + 0x40)))(p);
        HideHelpTextLayer(p);
        PlayMotionWithCallback(p + 0x66c4, 0, ((u32 *)gNoCallback)[0], ((u32 *)gNoCallback)[1]);
        JumpObjectMotionToEnd(p + 0x66c4);
    }
    LoadScreenSoundGroup(gSound, 0x18);
    if (IsSaveFlag2ClearOrEditLocked()) {
        PlayMusicOnce(gSound, 0x163);
    }
}
