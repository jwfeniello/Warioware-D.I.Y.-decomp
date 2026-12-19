/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMainMenu ov001_021deaa4_usa_Function
#define gNoCallback target_020bfc00
#define gMainMenuSelection target_021a2b88
#define gBgLayers target_021a0ad0
#define gMainMenuCallbacks target_021e0580
#define GetPaletteIndexForTarget target_02007eb0
#define LoadScreenTilemap target_02009380
#define AddDisplayChild target_02010eb0
#define LoadCharacterGraphicsFile target_020088e0
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define LoadPaletteFileToBuffer target_02007a6c
#define AttachSpriteWidgetToVector target_020114b0
#define SetEntryAnimation target_02011960
#define gScreens target_020c94f4
#define LoadPaletteFile target_02007a58
#define str_MainMenuO_00_NCLR target_021e0f78
#define str_MainMenuO_00_NCGR_P target_021e100c
#define gSubBg1 target_021a0b34
#define SetUpMainMenu_data_021e0628 target_021e0628
#define SetUpMainMenu_data_021e063c target_021e063c
#define LoadMessageBank target_0200c2e0
#define SetRomDirectory target_0200136c
#define LoadObjCharFile target_0200aff0
#define SetTilemapFormatAndSize target_02008ddc
#define FillTilemapRange target_02008e20
#define ClearVramTile target_020085c0
#define FX_Inv target_0208f6e8
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define str_Menu_MainMenu target_021e0f54
#define gPalettes target_021a0a6c
#define str_MainMenuB_00_NCLR target_021e0f64
#define str_MainMenuB_01_NCLR target_021e0f8c
#define str_MainMenuB_07_NCLR target_021e0fa0
#define str_MainMenuB_08_NCLR target_021e0fb4
#define str_MainMenuB_00_NCGR_P target_021e0fc8
#define str_MainMenuB_07_NCGR_P target_021e0fdc
#define str_MainMenuB_06Affin_NCGR_P target_021e0ff0
#define str_MainMenuB_00_NSCR target_021e1020
#define gSubBg3 target_021a0b5c
#define str_MainMenuSkyAffin_NSCR target_021e1034
#define gMainBg1 target_021a0ae4
#define str_MainMenuSignBoard_NSCR target_021e104c
#define str_MainMenuO_00_NCER target_021e1064
#define str_MainMenuO_00_NANR target_021e1078
#define SetUpMainMenu_data_021e03f0 target_021e03f0
#define SetUpMainMenu_data_021e03b0 target_021e03b0
#define gSaveManager target_021a2d24
#define str_Menu_Misc_ov001 target_021e108c
#define str_MBaseWindow2_NSCR_ov001 target_021e1098
#define gSaveRecord2000 target_021a4d24
#define FreeMainMenuResources target_021df56c
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define ClearAllBgLayers target_02009b8c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define ResumeTutorialScript target_02046d6c
#define SetUpSceneBalloon target_02039d9c
#define MoveLeftThen target_0200f3b4
#define ShowMainMenuSign target_021dfce8
#define CopyTilemap target_02008fe0
#define StartDisplayFade target_02012198
#define ShowDateTimeQuestion target_021e014c
#define ShowPromptChoice2 target_02038290
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 gMessageBank[];
extern "C" u8 gScreens[];
extern "C" u8 str_Menu_MainMenu[];
extern "C" u8 gPalettes[];
extern "C" u8 str_MainMenuB_00_NCLR[];
extern "C" u8 str_MainMenuO_00_NCLR[];
extern "C" u8 str_MainMenuB_01_NCLR[];
extern "C" u8 str_MainMenuB_07_NCLR[];
extern "C" u8 str_MainMenuB_08_NCLR[];
extern "C" u8 str_MainMenuB_00_NCGR_P[];
extern "C" u8 str_MainMenuB_07_NCGR_P[];
extern "C" u8 str_MainMenuB_06Affin_NCGR_P[];
extern "C" u8 str_MainMenuO_00_NCGR_P[];
extern "C" u8 gBgLayers[];
extern "C" u8 target_021a0b20[];
extern "C" u8 gSubBg1[];
extern "C" u8 str_MainMenuB_00_NSCR[];
extern "C" u8 gSubBg3[];
extern "C" u8 str_MainMenuSkyAffin_NSCR[];
extern "C" u8 gMainBg1[];
extern "C" u32 SetUpMainMenu_data_021e0628[];
extern "C" u32 SetUpMainMenu_data_021e063c[];
extern "C" u8 str_MainMenuSignBoard_NSCR[];
extern "C" u8 str_MainMenuO_00_NCER[];
extern "C" u8 str_MainMenuO_00_NANR[];
extern "C" u8 target_021e0c94[];
extern "C" u8 SetUpMainMenu_data_021e03f0[];
extern "C" u8 target_021e0994[];
extern "C" u8 SetUpMainMenu_data_021e03b0[];
extern "C" s32 gMainMenuCallbacks[];
extern "C" u32 gMainMenuSelection;
extern "C" u32 target_021e037c[];
extern "C" u8 gSaveManager[];
extern "C" u32 gNoCallback[];
extern "C" u32 target_021e0678[];
extern "C" u32 target_021e0650[];
extern "C" u32 target_021e0664[];
extern "C" u8 target_021a0b48[];
extern "C" u8 str_Menu_Misc_ov001[];
extern "C" u8 str_MBaseWindow2_NSCR_ov001[];
extern "C" u8 gSaveRecord2000[];
extern "C" u8 gSaveManagerHigh[];

extern "C" s32 FreeMainMenuResources(...);
extern "C" s32 LoadMessageBank(...);
extern "C" s32 ResetScreenSettings(...);
extern "C" s32 ApplyDisplaySettings(...);
extern "C" s32 SetRomDirectory(...);
extern "C" s32 GetPaletteIndexForTarget(...);
extern "C" s32 LoadPaletteFile(...);
extern "C" s32 LoadPaletteFileToBuffer(...);
extern "C" s32 LoadCharacterGraphicsFile(...);
extern "C" s32 LoadObjCharFile(...);
extern "C" s32 ResetBackgroundLayers(...);
extern "C" s32 ClearAllBgLayers(...);
extern "C" s32 SetTilemapFormatAndSize(...);
extern "C" s32 LoadScreenTilemap(...);
extern "C" s32 FillTilemapRange(...);
extern "C" s32 LoadCanvasCharFileWithFormat(...);
extern "C" s32 LoadCellBankFile(...);
extern "C" s32 LoadAnimationBankFile(...);
extern "C" s32 ClearVramTile(...);
extern "C" s32 AttachSpriteWidgetToVector(...);
extern "C" s32 AddDisplayChild(...);
extern "C" s32 ResumeTutorialScript(...);
extern "C" s32 SetUpSceneBalloon(...);
extern "C" s32 SetEntryAnimation(...);
extern "C" s32 MoveLeftThen(...);
extern "C" s32 ShowMainMenuSign(...);
extern "C" s32 CopyTilemap(...);
extern "C" s32 FX_Inv(...);
extern "C" s32 StartDisplayFade(...);
extern "C" s32 ShowDateTimeQuestion(...);
extern "C" s32 ShowPromptChoice2(...);
extern "C" s32 GetMessageString(...);
extern "C" s32 SizePromptToText(...);
extern "C" s32 ShowPromptSingleA(...);

#define PW(o) (*(s32 *)(p + (o)))
#define GW(o) (*(s32 *)(gScreens + (o)))
#define SLOT(r) (gPalettes + (r) * 0xc)
#define NODE(p) ((p) != 0 ? (p) + 0x38 : 0)

/* Loads the main menu's graphics, places its sprites and shows the selected
 * building, then asks what is due at the start: the date and time on a new
 * save, a warning when the date went back or the cartridge was used in
 * another system, or starts the tutorial script that waits. */
extern "C" void SetUpMainMenu(u8 *p)
{
    s32 i;
    s32 r;

    FreeMainMenuResources(p);
    LoadMessageBank(gMessageBank, 1);
    LoadMessageBank(gMessageBank, 2);
    ResetScreenSettings(gScreens);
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
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(str_Menu_MainMenu);

    r = GetPaletteIndexForTarget(0x14);
    LoadPaletteFile(SLOT(r), str_MainMenuB_00_NCLR, 0);
    r = GetPaletteIndexForTarget(0x18);
    LoadPaletteFile(SLOT(r), str_MainMenuO_00_NCLR, 0);
    r = GetPaletteIndexForTarget(0x28);
    LoadPaletteFile(SLOT(r), str_MainMenuO_00_NCLR, 0);
    r = GetPaletteIndexForTarget(0x24);
    LoadPaletteFileToBuffer(SLOT(r), str_MainMenuB_01_NCLR, 0x40, 0x40, 0xe0);
    r = GetPaletteIndexForTarget(0x24);
    LoadPaletteFileToBuffer(SLOT(r), str_MainMenuB_07_NCLR, 0x100, 0x100, 0x20);
    r = GetPaletteIndexForTarget(0x24);
    LoadPaletteFileToBuffer(SLOT(r), str_MainMenuB_08_NCLR, 0x120, 0x120, 0x20);

    LoadCharacterGraphicsFile(0x14, str_MainMenuB_00_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x24, str_MainMenuB_07_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x27, str_MainMenuB_06Affin_NCGR_P, 0, 1);
    LoadObjCharFile(0x10, str_MainMenuO_00_NCGR_P, 0, 1);
    LoadObjCharFile(0x20, str_MainMenuO_00_NCGR_P, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    ClearAllBgLayers(gBgLayers);
    SetTilemapFormatAndSize(target_021a0b20, 3, 0);
    SetTilemapFormatAndSize(gSubBg1, 3, 0);
    LoadScreenTilemap(gBgLayers, str_MainMenuB_00_NSCR, 0, 0);
    LoadScreenTilemap(gSubBg3, str_MainMenuSkyAffin_NSCR, 0, 0);
    gBgLayers[0x10] = 1;
    gBgLayers[0x24] = 1;
    gBgLayers[0x60] = 1;
    gBgLayers[0x74] = 1;
    gBgLayers[0x88] = 1;
    gBgLayers[0x9c] = 1;
    FillTilemapRange(gMainBg1, 0);

    for (i = 0; i < 5; i++) {
        LoadCanvasCharFileWithFormat(p + 0x24d8 + i * 0x28, SetUpMainMenu_data_021e0628[i], 0, 1);
        LoadScreenTilemap(p + 0x25a0 + i * 0x14, SetUpMainMenu_data_021e063c[i], 0, 0);
    }
    LoadScreenTilemap(p + 0x2604, str_MainMenuSignBoard_NSCR, 0, 0);
    PW(0x24c8) = LoadCellBankFile(p + 0x24d0, str_MainMenuO_00_NCER, 0);
    PW(0x24cc) = LoadAnimationBankFile(p + 0x24d4, str_MainMenuO_00_NANR, 0);
    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);

    AttachSpriteWidgetToVector(p + 0x263c, p + 0x2714, target_021e0c94, 0xb, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x36e4, p + 0x37bc, SetUpMainMenu_data_021e03f0, 2, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x3a9c, p + 0x3b74, target_021e0994, 2, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AttachSpriteWidgetToVector(p + 0x3e54, p + 0x3f2c, SetUpMainMenu_data_021e03b0, 1, NODE(p), PW(0x24d0), PW(0x24d4), 0);
    AddDisplayChild(p + 0x38, p + 0x263c);
    AddDisplayChild(p + 0x38, p + 0x36e4);
    AddDisplayChild(p + 0x38, p + 0x3a9c);
    AddDisplayChild(p + 0x38, p + 0x3e54);
    AddDisplayChild(p + 0x38, p + 0x409c);
    AddDisplayChild(p + 0x38, p + 0x4178);
    AddDisplayChild(p + 0x38, p + 0x19c);

    if (ResumeTutorialScript(p + 0x4178) != 0) {
        SetUpSceneBalloon(p);
        PW(0x41d0) = (s32)NODE(p);
        PW(0x4290) = (s32)(p + 0x409c);
        PW(0x4294) = (s32)(p + 0xedc);
        PW(0x4460) = gMainMenuCallbacks[0x90 / 4];
        PW(0x4464) = gMainMenuCallbacks[0x94 / 4] - 0x70;
    }

    s32 found = gMainMenuSelection != 0;
    for (i = 0; i <= 4; i++) {
        if (gSaveManager[target_021e037c[i] + 0x2b1c] != 0) {
            if (!found)
                gMainMenuSelection = i;
            found = 1;
        } else {
            SetEntryAnimation(p + 0x2714 + i * 0x170, 0, 1);
            PW(i * 0x170 + 0x2780) = gNoCallback[0];
            PW(i * 0x170 + 0x2784) = gNoCallback[1];
        }
    }

    r = GetPaletteIndexForTarget(0x24);
    LoadPaletteFileToBuffer(SLOT(r), target_021e0678[gMainMenuSelection], 0, 0, 0x40);
    LoadCharacterGraphicsFile(0x25, SetUpMainMenu_data_021e0628[gMainMenuSelection], 0, 1);
    LoadCharacterGraphicsFile(0x26, target_021e0650[gMainMenuSelection], 0, 1);
    LoadScreenTilemap(gSubBg1, SetUpMainMenu_data_021e063c[gMainMenuSelection], 0, 0);
    LoadScreenTilemap(target_021a0b48, target_021e0664[gMainMenuSelection], 0, 0);
    for (i = 5; i <= 9; i++)
        SetEntryAnimation(p + 0x2714 + i * 0x170, 0, 0);
    SetEntryAnimation(p + 0x2714 + (gMainMenuSelection + 5) * 0x170, 0, 1);
    SetEntryAnimation(p + 0x3574, 0, gMainMenuSelection);
    {
        u8 *e = p + 0x2714 + gMainMenuSelection * 0x170;
        s16 y = *(s16 *)(e + 0x16);
        s16 x = *(s16 *)(e + 0x14);
        *(s16 *)(p + 0x3588) = x;
        *(s16 *)(p + 0x358a) = y;
    }
    MoveLeftThen(p + 0x3f2c, 0x68, 8, NODE(p), gNoCallback[0], gNoCallback[1]);
    ShowMainMenuSign(p);
    PW(0x40f4) = (s32)NODE(p);
    p[0x40bd] = (p[0x40bd] & ~1) | 1;
    FillTilemapRange(target_021a0b20, 0);
    CopyTilemap(target_021a0b20, 0, 4, p + 0x2604);
    GW(0x1b4) = -0x22;
    GW(0x1b8) = -0x25;
    GW(0x1ac) = 0x8e;
    GW(0x1b0) = 0x82;
    r = FX_Inv(PW(0x448c));
    GW(0x19c) = r;
    GW(0x1a0) = 0;
    GW(0x1a4) = 0;
    GW(0x1a8) = r;
    GW(0x1cc) = 0x9a;
    GW(0x1d0) = 0x9a;
    r = FX_Inv(PW(0x4490));
    GW(0x1bc) = r;
    GW(0x1c0) = 0;
    GW(0x1c4) = 0;
    GW(0x1c8) = r;
    StartDisplayFade(p + 0x409c, 1, 0x10, 1, 1);
    PW(0x4150) = gNoCallback[0];
    PW(0x4154) = gNoCallback[1];
    SetRomDirectory(str_Menu_Misc_ov001);
    LoadScreenTilemap(p + 0x2618, str_MBaseWindow2_NSCR_ov001, 0, 0);

    if ((*(u32 *)(gSaveRecord2000 + 0xb2c) & 0x1000) == 0) {
        ShowDateTimeQuestion(p);
        s32 z0 = gNoCallback[0];
        s32 z1 = gNoCallback[1];
        ShowPromptChoice2(p, 0, gMainMenuCallbacks[0x50 / 4], gMainMenuCallbacks[0x54 / 4] - 0x70,
                        gMainMenuCallbacks[0], gMainMenuCallbacks[1] - 0x70, z0, z1, z0, z1, z0, z1);
    } else if (gSaveManagerHigh[0xb28] != 0) {
        r = GetMessageString(gMessageBank, 0x10008);
        SizePromptToText(p, p + 0x2618, r, 0x200, 1, 0xb, 0xc, 0x14);
        ShowPromptSingleA(p, gNoCallback[0], gNoCallback[1], gNoCallback[0], gNoCallback[1]);
        gSaveManagerHigh[0xb28] = 0;
    } else if (gSaveManagerHigh[0xb29] != 0) {
        r = GetMessageString(gMessageBank, 0x10009);
        SizePromptToText(p, p + 0x2618, r, 0x200, 1, 0xb, 0xc, 0x14);
        ShowPromptSingleA(p, gMainMenuCallbacks[0x68 / 4], gMainMenuCallbacks[0x6c / 4] - 0x70,
                        gNoCallback[0], gNoCallback[1]);
        gSaveManagerHigh[0xb29] = 0;
    }
}
