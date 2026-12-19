/* WarioWare D.I.Y., ARM946E-S. ov002 scene object initialisation. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpShopScene ov002_021e0124_usa_SceneInit
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadScreenTilemap target_02009380
#define SetSlideInFromLeft target_0200f67c
#define gSound target_020ca010
#define ApplyDisplaySettings target_02003e9c
#define LoadPaletteFileForTarget target_02007f08
#define LoadObjCharFile target_0200aff0
#define AllocateTilemapCells target_02008d08
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define SetSpriteAnimParams target_020118bc
#define SetSlideInFromBottom target_0200f610
#define gShopStageTileLayout target_021f1d4c
#define LoadMessageBank target_0200c2e0
#define SetRomDirectory target_0200136c
#define SetUpCase target_02040a8c
#define SetCaseTitleSprite target_02042af0
#define SetCaseAuthorSprite target_02042b08
#define AddDisplayChild target_02010eb0
#define SetSlideInFromRight target_0200f5e0
#define LoadScreenSoundGroup target_0200604c
#define PlayMusicOnce target_02005f30
#define gMessageBank target_021a2760
#define str_ShopBHome_NCGR_P target_021f2460
#define gSaveRecord2000 target_021a4d24
#define gPalettes target_021a0a6c
#define ReleaseSceneResources_021e1964 target_021e1964
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define AllocPalette target_02007994
#define LoadPaletteFile target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define InitCanvasSurface target_01ff82f0
#define ResetBackgroundLayers target_02009b20
#define SetTilemapFormatAndSize target_02008ddc
#define ClearAllBgLayers target_02009b8c
#define LoadRackTilemap target_021e74ac
#define ClearVramTile target_020085c0
#define AttachSpriteWidgetToVector target_020114b0
#define MoveDisplayObjectBy target_0200efac
#define JumpObjectMotionToEnd target_0200e360
#define SetCaseTitleMark target_02042b20
#define SetCaseBrandSprite target_02042b3c
#define SetCaseOriginSprite target_02042b54
#define SetCaseLengthDigits target_02042bc4
#define SetCaseSprite234 target_02042b6c
#define SetCaseDateSprite target_02042b98
#define SetCaseBackDigit target_02042bf4
#define SetCaseChartMark target_02042c20
#define StartWidgetHop target_02039948
#define SetSlideInFromTop target_0200f5a4
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveShopSprite target_021e194c
#define LoadShelf target_0203d88c
#define SetSlideOutUp target_0200f4f8
#define HideShopControls target_021e751c
#define LoadMessageWindowThunk target_02043688
#define OpenMessageWindow target_02043aa0
#define FillTilemapRange target_02008e20
#define SetupHelpTextLayer target_02016fe4
#define SetHelpTextAndRestart target_020176ac
#define HideMask target_02045e50
#define ResumeTutorialScript target_02046d6c
#define SetUpSceneBalloon target_02039d9c
#define SetUpEventProcSprite target_02046ca8
#define StartMenuZoom target_021eb2c8
#define str_Menu_Shop_ov002 target_021f2414
#define str_ShopBHome_NCLR target_021f2420
#define str_ShopO_00_NCLR target_021f2430
#define str_ShopO_01_NCLR target_021f2440
#define str_ShopBLogo_NCLR target_021f2450
#define str_ShopO_00_NCGR_P target_021f2474
#define str_ShopO_Shelf_NCGR_P_ov002 target_021f2484
#define str_ShopO_01_NCGR_P target_021f2498
#define SetUpShopScene_data_021ed31c target_021ed31c
#define SetUpShopScene_data_021ed33c target_021ed33c
#define str_ShopBLogo_NCGR_P target_021f24a8
#define gSubBg3 target_021a0b5c
#define SetUpShopScene_data_021ed3f0 target_021ed3f0
#define str_ShopLogo_NSCR target_021f24bc
#define str_ShopO_00_NCER target_021f24cc
#define str_ShopO_00_NANR target_021f24dc
#define str_ShopO_01_NCER target_021f24ec
#define str_ShopO_01_NANR target_021f24fc
#define str_ShopO_Shelf_NCER_ov002 target_021f250c
#define str_ShopO_Shelf_NANR_ov002 target_021f2520
#define str_Menu_Misc_ov002 target_021f2534
#define str_MBaseWindow1_NSCR_ov002 target_021f2540
#define str_MBaseWindow2_NSCR_ov002 target_021f2554
#define SetUpShopScene_data_021edcdc target_021edcdc
#define SetUpShopScene_data_021ee09c target_021ee09c
#define SetUpShopScene_data_021ee49c target_021ee49c
#define SetUpShopScene_data_021ed75c target_021ed75c
#define SetUpShopScene_data_021ed69c target_021ed69c
#define SetUpShopScene_data_021ed59c target_021ed59c
#define SetUpShopScene_data_021ed61c target_021ed61c
#define SetUpShopScene_data_021ed444 target_021ed444
#define SetUpShopScene_data_021ed484 target_021ed484
#define gSubBg1 target_021a0b34
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/shop.h"
typedef void (*VFn2)(void *, void *, u8 *);

extern "C" {
void ReleaseSceneResources_021e1964(ShopScene *);
void InitializeScenePromptControls(ShopScene *);
void LoadMessageBank(void *, s32);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
void SetRomDirectory(void *);
void LoadPaletteFileForTarget(void *, s32, void *, s32);
void AllocPalette(void *, s32);
void LoadPaletteFile(void *, void *, s32);
void LoadCharacterGraphicsFile(s32, void *, s32, s32);
void LoadObjCharFile(s32, void *, s32, s32);
void LoadCanvasCharFileWithFormat(void *, void *, s32, s32);
void InitCanvasSurface(void *, s32, s32);
void ResetBackgroundLayers(void *);
void AllocateTilemapCells(void *, s32);
void SetTilemapFormatAndSize(void *, s32, s32);
void ClearAllBgLayers(void *);
void LoadScreenTilemap(void *, void *, s32, s32);
void LoadRackTilemap(ShopScene *, u32);
u32 LoadCellBankFile(void *, void *, s32);
u32 LoadAnimationBankFile(void *, void *, s32);
void ClearVramTile(s32, s32);
void AttachSpriteWidgetToVector(void *, void *, void *, s32, u8 *, u32, u32, s32);
void MoveDisplayObjectBy(void *, s32, s32, s32, s32);
void JumpObjectMotionToEnd(void *);
void SetSlideInFromLeft(void *, s32);
void SetUpCase(void *, s32, s32, s32);
void SetCaseTitleSprite(void *, void *);
void SetCaseAuthorSprite(void *, void *);
void SetCaseTitleMark(void *, void *);
void SetCaseBrandSprite(void *, void *);
void SetCaseOriginSprite(void *, void *);
void SetCaseLengthDigits(void *, void *, void *, void *);
void SetCaseSprite234(void *, s32, void *);
void SetCaseDateSprite(void *, s32, void *);
void SetCaseBackDigit(void *, s32, void *);
void SetCaseChartMark(void *, void *);
void SetControlVisibility(void *, s32);
void StartWidgetHop(void *);
void SetSlideInFromTop(void *, s32);
void SetSpriteAnimParams(void *, u32, u32, s32);
void SetSpriteAnimationIndex(void *, s32);
void MoveShopSprite(void *, s32, s32);
int AddDisplayChild(void *, void *);
void LoadShelf(void *, u32, u32, s32);
void SetSlideOutUp(void *, s32);
void SetSlideInFromRight(void *, s32);
void SetSlideInFromBottom(void *, s32);
void HideShopControls(ShopScene *);
void LoadMessageWindowThunk(void *);
void OpenMessageWindow(void *, s32);
void FillTilemapRange(void *, s32);
void SetupHelpTextLayer(void *, s32, s32, void *, s32, s32);
void SetHelpTextAndRestart(void *, s32);
void HideMask(void *);
s32 ResumeTutorialScript(void *);
void SetUpSceneBalloon(ShopScene *);
void SetUpEventProcSprite(void *, u32, u32, s32, s32);
void StartMenuZoom(ShopScene *, s32, s32, s32);
void LoadScreenSoundGroup(void *, s32);
void PlayMusicOnce(void *, s32);

extern u8 gMessageBank[];
/* File names: Menu/Shop and the shop's palettes (NCLR), characters (NCGR),
 * cells (NCER) and animations (NANR); see the strings at 021f2414-021f2554. */
extern u8 str_Menu_Shop_ov002[];    /* "Menu/Shop" */
extern u8 str_ShopBHome_NCLR[];    /* "ShopBHome.NCLR" */
extern u8 str_ShopO_00_NCLR[];    /* "ShopO_00.NCLR" */
extern u8 str_ShopO_01_NCLR[];    /* "ShopO_01.NCLR" */
extern u8 str_ShopBLogo_NCLR[];    /* "ShopBLogo.NCLR" */
extern u8 str_ShopBHome_NCGR_P[];    /* "ShopBHome.NCGR.P" */
extern u8 str_ShopO_00_NCGR_P[];    /* "ShopO_00.NCGR.P" */
extern u8 str_ShopO_Shelf_NCGR_P_ov002[];    /* "ShopO_Shelf.NCGR.P" */
extern u8 str_ShopO_01_NCGR_P[];    /* "ShopO_01.NCGR.P" */
extern void *SetUpShopScene_data_021ed31c[]; /* ShopBBackT{G,R,M,I}.NCGR.P */
extern void *SetUpShopScene_data_021ed33c[]; /* ShopBBooth{G,R,M,I}.NCGR.P */
extern u8 str_ShopBLogo_NCGR_P[];    /* "ShopBLogo.NCGR.P" */
extern u8 gSubBg3[];            /* gBgLayers[7] */
extern void *SetUpShopScene_data_021ed3f0[]; /* ShopBooth{G,R,M,I}0.NSCR, then ...1 */
extern s32 gShopEntryMode;
extern u8 str_ShopLogo_NSCR[]; /* "ShopLogo.NSCR" */
extern u32 gShopOption;
extern u8 str_ShopO_00_NCER[]; /* "ShopO_00.NCER" */
extern u8 str_ShopO_00_NANR[]; /* "ShopO_00.NANR" */
extern u8 str_ShopO_01_NCER[]; /* "ShopO_01.NCER" */
extern u8 str_ShopO_01_NANR[]; /* "ShopO_01.NANR" */
extern u8 str_ShopO_Shelf_NCER_ov002[]; /* "ShopO_Shelf.NCER" */
extern u8 str_ShopO_Shelf_NANR_ov002[]; /* "ShopO_Shelf.NANR" */
extern u8 str_Menu_Misc_ov002[]; /* "Menu/Misc" */
extern u8 str_MBaseWindow1_NSCR_ov002[]; /* "MBaseWindow1.NSCR" */
extern u8 str_MBaseWindow2_NSCR_ov002[]; /* "MBaseWindow2.NSCR" */
/* Layout tables of the sprite lists (0x40-byte records: x at +2, y at +4). */
extern u8 SetUpShopScene_data_021edcdc[];
extern u8 SetUpShopScene_data_021ee09c[];
extern u8 SetUpShopScene_data_021ee49c[];
extern u8 SetUpShopScene_data_021ed75c[];
extern u8 SetUpShopScene_data_021ed69c[];
extern u8 SetUpShopScene_data_021ed59c[];
extern u8 SetUpShopScene_data_021ed61c[];
extern u8 gShopSteps[];
extern u8 target_021f088c[];
extern u8 target_021f0dcc[];
extern u8 target_021f0354[];
extern u8 SetUpShopScene_data_021ed444[];
extern u8 target_021f170c[];
extern u8 target_021f11cc[];
extern u8 gShopStageTileLayout[];
extern u8 gSaveRecord2000[]; /* gSaveManager + 0x2000 */
extern u8 target_021f070c[];
extern u8 target_021a2b68;
extern u8 target_021f014c[];
extern u8 target_021f01cc[];
extern u8 target_021ed51c[];
extern u8 target_021f060c[];
extern u8 SetUpShopScene_data_021ed484[];
extern s32 gShopView;
extern u8 target_0219f010[];
extern u8 gSound[];
}

/* A layout record (0x40 bytes) of the stage tiles' table. */
struct Rec40 {
    s16 a, x, y;
    u8 pad[0x3a];
};

/* The scene as C++ classes: the base up to the control, and the control
 * as a second base class. RECEIVER casts to the second base, which tests
 * for null as the retail code does; plain &scene->base.control compiles
 * differently. */
struct SceneHead {
    u8 pad[0x38];
};

struct SceneControlPart {
    int dummy;
};

struct SceneAsClasses : SceneHead, SceneControlPart {};

/* The scene's own virtual functions; slot 16 is HideShopMessage. */
struct SceneVirtuals {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void showEditorPanel();
};

#define RECEIVER ((u8 *)static_cast<SceneControlPart *>((SceneAsClasses *)scene))
/* Attaches `count` sprites of `sprites` to `list` from layout `table`,
 * drawn with sprite set `set`. */
#define ATTACH(list, sprites, table, count, set)                                                   \
    AttachSpriteWidgetToVector(&(list), (sprites), (table), (count), RECEIVER, (set).cells,        \
                               (set).animations, 0)
#pragma always_inline on

struct Vec2 {
    s32 x, y;
};

/* Stores entry `index` of gShopSteps in `dst` with the adjustment lowered
 * by SCENE_CALLBACK_ADJUST (copied as two words, as the matched code was
 * compiled). */
#define STEP(dst, index)                                                                           \
    {                                                                                              \
        Vec2 t_ = *(Vec2 *)(gShopSteps + (index) * 8);                                             \
        t_.y -= SCENE_CALLBACK_ADJUST;                                                             \
        *(Vec2 *)&(dst) = t_;                                                                      \
    }
#define ADDOBJ(member) AddDisplayChild(&scene->base.control, &(member))

/* Sets the shop scene up (called by the start routine and
 * ShowSceneGridMenuScreen): frees what was loaded, loads message banks 5
 * and 6, sets both screens up, loads the shop's graphics, builds every
 * sprite list from its layout table and attaches the members to the
 * scene's control, hides the last four stages unless they are unlocked,
 * starts the tutorial control when a tutorial script is ready, resets the
 * zoom to 1.0 and starts the music. */
extern "C" void SetUpShopScene(ShopScene *scene) {

    u32 saved;
    u8 flag;

    ReleaseSceneResources_021e1964(scene);
    InitializeScenePromptControls(scene);
    LoadMessageBank(gMessageBank, 5);
    LoadMessageBank(gMessageBank, 6);
    /* Both screens' settings; the fields scene.h does not name are written
     * by byte offset from gScreens[0] (0x128 and up: the sub screen). */
    ResetScreenSettings(gScreens);
    gScreens[SCREEN_SUB].layers = 0x15;
    gScreens[SCREEN_SUB].unknown6C = 0;
    SHOP_SCREEN_WORD(0x190) = 1;
    SHOP_SCREEN_WORD(0x198) = 2;
    gScreens[SCREEN_SUB].unknown64 = 3;
    gScreens[SCREEN_SUB].unknown14 = 0;
    SHOP_SCREEN_WORD(0x14c) = 1;
    SHOP_SCREEN_WORD(0x15c) = 0;
    SHOP_SCREEN_WORD(0x174) = 0;
    SHOP_SCREEN_WORD(0x148) = 1;
    SHOP_SCREEN_WORD(0x158) = 5;
    gScreens[SCREEN_SUB].unknown48 = 3;
    gScreens[SCREEN_SUB].unknown60 = 7;
    SHOP_SCREEN_WORD(0x224) = 0x1f;
    SHOP_SCREEN_WORD(0x234) = 0x1d;
    SHOP_SCREEN_WORD(0x4) = 2;
    gScreens[SCREEN_MAIN].layers = 0x13;
    SHOP_SCREEN_WORD(0x68) = 0;
    SHOP_SCREEN_WORD(0x70) = 1;
    gScreens[SCREEN_MAIN].unknown6C = 2;
    gScreens[SCREEN_MAIN].unknown64 = 3;
    gScreens[SCREEN_MAIN].unknown14 = 0;
    SHOP_SCREEN_WORD(0x24) = 0;
    SHOP_SCREEN_WORD(0x34) = 2;
    SHOP_SCREEN_WORD(0x38) = 1;
    SHOP_SCREEN_WORD(0x50) = 1;
    SHOP_SCREEN_WORD(0x20) = 1;
    SHOP_SCREEN_WORD(0x30) = 1;
    gScreens[SCREEN_MAIN].unknown48 = 5;
    gScreens[SCREEN_MAIN].unknown60 = 3;
    SHOP_SCREEN_WORD(0x114) = 0;
    SHOP_SCREEN_WORD(0xd4) = 0;
    SHOP_SCREEN_WORD(0xdc) = 0;
    SHOP_SCREEN_WORD(0xd8) = 0;
    SHOP_SCREEN_WORD(0xe0) = 0xc0;
    ApplyDisplaySettings(gScreens);

    SetRomDirectory(str_Menu_Shop_ov002);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_ShopBHome_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x18, str_ShopO_00_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x28, str_ShopO_01_NCLR, 0);
    AllocPalette(&scene->logoPalette, 0x100);
    LoadPaletteFile(&scene->logoPalette, str_ShopBLogo_NCLR, 0);
    LoadCharacterGraphicsFile(0x34, str_ShopBHome_NCGR_P, 0, 1);
    LoadObjCharFile(0x10, str_ShopO_00_NCGR_P, 0, 1);
    LoadObjCharFile(0x10, str_ShopO_Shelf_NCGR_P_ov002, 0x18000, 1);
    LoadObjCharFile(0x20, str_ShopO_01_NCGR_P, 0, 1);
    for (s32 i = 0; i < SHOP_BOOTHS; i++) {
        LoadCanvasCharFileWithFormat(&scene->boothTopImages[i], SetUpShopScene_data_021ed31c[i], 0, 1);
        LoadCanvasCharFileWithFormat(&scene->boothImages[i], SetUpShopScene_data_021ed33c[i], 0, 1);
    }
    LoadCanvasCharFileWithFormat(&scene->homeImage, str_ShopBHome_NCGR_P, 0, 1);
    LoadCanvasCharFileWithFormat(&scene->logoImage, str_ShopBLogo_NCGR_P, 0, 1);
    InitCanvasSurface(&scene->image2688, 0x17, 0x11);

    ResetBackgroundLayers(gBgLayers);
    AllocateTilemapCells(&gSubBg1, 3);
    AllocateTilemapCells(gSubBg3, 3);
    AllocateTilemapCells(&gMainBg2, 2);
    SetTilemapFormatAndSize(&gMainBg3, 3, 0);
    ClearAllBgLayers(gBgLayers);
    gBgLayers[0].visible = 1;
    gBgLayers[1].visible = 1;
    gBgLayers[2].visible = 1;
    gBgLayers[3].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    gBgLayers[7].visible = 1;
    gBgLayers[6].visible = 1;
    for (s32 i = 0; i < SHOP_BOOTHS; i++) {
        LoadScreenTilemap(&scene->boothTilemaps[i],
                          SetUpShopScene_data_021ed3f0[i + (gShopEntryMode == 2 ? 4 : 0)], 0, 0);
    }
    LoadScreenTilemap(&scene->logoTilemap, str_ShopLogo_NSCR, 0, 0);
    LoadRackTilemap(scene, gShopOption);

    scene->spriteSets[0].files[0] =
        (void *)LoadCellBankFile(&scene->spriteSets[0].cells, str_ShopO_00_NCER, 0);
    scene->spriteSets[0].files[1] =
        (void *)LoadAnimationBankFile(&scene->spriteSets[0].animations, str_ShopO_00_NANR, 0);
    scene->spriteSets[1].files[0] =
        (void *)LoadCellBankFile(&scene->spriteSets[1].cells, str_ShopO_01_NCER, 0);
    scene->spriteSets[1].files[1] =
        (void *)LoadAnimationBankFile(&scene->spriteSets[1].animations, str_ShopO_01_NANR, 0);
    scene->spriteSets[2].files[0] =
        (void *)LoadCellBankFile(&scene->spriteSets[2].cells, str_ShopO_Shelf_NCER_ov002, 0);
    scene->spriteSets[2].files[1] =
        (void *)LoadAnimationBankFile(&scene->spriteSets[2].animations, str_ShopO_Shelf_NANR_ov002, 0);
    ClearVramTile(0x27, 0);
    SetRomDirectory(str_Menu_Misc_ov002);
    LoadScreenTilemap(&scene->windowTilemap, str_MBaseWindow1_NSCR_ov002, 0, 0);
    LoadScreenTilemap(&scene->windowTilemap2, str_MBaseWindow2_NSCR_ov002, 0, 0);

    /* Sprite set 1 (ShopO_01): */
    ATTACH(scene->list275C, scene->sprites2834, SetUpShopScene_data_021edcdc, 0xf, scene->spriteSets[1]);
    scene->list275C.receiver = RECEIVER;
    MoveDisplayObjectBy(&scene->list275C, 0, -0xc0, 0x10, 2);
    JumpObjectMotionToEnd(&scene->list275C);
    for (s32 i = 0; i <= 4; i++) {
        /* OAM priority 1 (SCENE_SPRITE_PRIORITY_MASK of `attributes`); the
         * address is computed by bytes, as the matched code was compiled. */
        struct Attr2 {
            u16 low : 10, priority : 2, palette : 4;
        };

        u8 *sprite = (u8 *)scene->sprites2834 + i * 0x170;
        ((Attr2 *)(sprite + 0x164))->priority = 1;
    }

    ATTACH(scene->statList, scene->statSprites, SetUpShopScene_data_021ee09c, 0x10, scene->spriteSets[1]);
    scene->statList.receiver = RECEIVER;
    SetSlideInFromLeft(&scene->statList, 0x40);

    SetUpCase(&scene->itemPanel, 0x25, 0, 0);
    scene->itemPanel.callbackReceiver = RECEIVER;
    ATTACH(scene->itemPanel, scene->itemSprites, SetUpShopScene_data_021ee49c, 0x26, scene->spriteSets[1]);
    SetCaseTitleSprite(&scene->itemPanel, &scene->itemSprites[0]);
    SetCaseAuthorSprite(&scene->itemPanel, &scene->itemSprites[1]);
    SetCaseTitleMark(&scene->itemPanel, &scene->itemSprites[2]);
    SetCaseBrandSprite(&scene->itemPanel, &scene->itemSprites[4]);
    SetCaseOriginSprite(&scene->itemPanel, &scene->itemSprites[3]);
    SetCaseLengthDigits(&scene->itemPanel, &scene->itemSprites[5], &scene->itemSprites[6],
                         &scene->itemSprites[7]);
    for (s32 i = 0; i < 0xf; i++)
        SetCaseSprite234(&scene->itemPanel, i, &scene->itemSprites[i + 8]);
    for (s32 i = 0; i < 6; i++)
        SetCaseDateSprite(&scene->itemPanel, i, &scene->itemSprites[i + 0x17]);
    for (s32 i = 0; i < 6; i++)
        SetCaseBackDigit(&scene->itemPanel, i, &scene->itemSprites[i + 0x1d]);
    SetCaseChartMark(&scene->itemPanel, &scene->itemSprites[35]);
    scene->itemPanel.unknown38 = 0x100;

    ATTACH(scene->scoreList, scene->scoreDigits, SetUpShopScene_data_021ed75c, 0xa, scene->spriteSets[1]);
    scene->scoreList.receiver = RECEIVER;
    SetSlideInFromLeft(&scene->scoreList, 0x40);

    SetUpCase(&scene->stagePlate, 0x25, 2, 0);
    SetCaseTitleSprite(&scene->stagePlate, &scene->plateSprites[0]);
    SetCaseAuthorSprite(&scene->stagePlate, &scene->plateSprites[1]);
    scene->stagePlate.base.callbackReceiver = RECEIVER;
    ATTACH(scene->stagePlate, scene->plateSprites, SetUpShopScene_data_021ed69c, 3, scene->spriteSets[1]);
    scene->stagePlate.base.x = 0x44;
    scene->stagePlate.base.y = 0x20;
    scene->stagePlate.base.unknown38 = 0x100;

    ATTACH(scene->list17828, scene->sprites17900, SetUpShopScene_data_021ed59c, 2, scene->spriteSets[1]);
    scene->list17828.receiver = RECEIVER;
    SetControlVisibility(&scene->sprites17900[1], 0);
    StartWidgetHop(&scene->sprites17900[0]);

    ATTACH(scene->slideList, scene->slideSprites, SetUpShopScene_data_021ed61c, 2, scene->spriteSets[1]);
    scene->slideList.receiver = RECEIVER;
    SetControlVisibility(&scene->slideSprites[0], 0);

    scene->widget3DC4.receiver = RECEIVER;
    *(u16 *)((u8 *)&scene->widget3DC4 + 0x14) = 0x80;
    *(u16 *)((u8 *)&scene->widget3DC4 + 0x16) = 0x60;
    *(u16 *)((u8 *)&scene->widget3DC4 + 0x1a) = 0x80;
    *(u16 *)((u8 *)&scene->widget3DC4 + 0x1c) = 0x60;
    STEP(*(SceneCallback *)((u8 *)&scene->widget3DC4 + 0x6c), SHOP_STEP_ACTIVATE_CURSOR);

    /* Sprite set 0 (ShopO_00): */
    ATTACH(scene->homeList, scene->homeSprites, target_021f088c, 9, scene->spriteSets[0]);
    for (s32 i = 0; i < 4; i++)
        scene->homeSprites[5 + i].id = (u8)i;
    scene->homeList.receiver = RECEIVER;

    ATTACH(scene->categoryList, scene->categorySprites, target_021f0dcc, 0x10,
           scene->spriteSets[0]);
    for (s32 i = 0; i < 3; i++)
        scene->categorySprites[4 + i].id = (u8)i;
    scene->categoryList.receiver = RECEIVER;
    SetSlideInFromTop(&scene->categorySprites[15], 0x20);

    ATTACH(scene->optionList, scene->optionSprites, target_021f0354, 3, scene->spriteSets[0]);
    scene->optionSprites[2].id = 0;
    scene->optionList.receiver = RECEIVER;

    ATTACH(scene->list6954, scene->sprites6A2C, SetUpShopScene_data_021ed444, 1, scene->spriteSets[0]);
    scene->list6954.receiver = RECEIVER;

    ATTACH(scene->tabList, scene->tabSprites, target_021f170c, 0x19, scene->spriteSets[0]);
    scene->tabList.receiver = RECEIVER;
    for (s32 i = 0; i < 3; i++)
        scene->tabSprites[3 + i].id = (u8)i;

    ATTACH(scene->entryList, scene->entrySprites, target_021f11cc, 0x15, scene->spriteSets[0]);
    scene->entryList.receiver = RECEIVER;

    /* The stages: 26 tiles from the table, and a mark over each of the 22
     * stages at its tile's position. */
    ATTACH(scene->stageList, scene->stageTiles, (void *)gShopStageTileLayout, 0x1a,
           scene->spriteSets[0]);
    for (s32 i = 0; i < SHOP_STAGES; i++) {
        s32 off = i * 0x170;
        /* Byte offsets from the array, as the matched code was compiled. */
        SetSpriteAnimParams((u8 *)scene->stageMarks + off, scene->spriteSets[0].cells,
                            scene->spriteSets[0].animations, 0);
        SetSpriteAnimationIndex((u8 *)scene->stageMarks + off + 0xc8, 0x70);
        SetControlVisibility((u8 *)scene->stageMarks + off, 0);
        *((u8 *)scene + off + 0xd5bc) = 1; /* stageMarks[i] + 0x18 */
        MoveShopSprite((u8 *)scene->stageMarks + off,
                                   ((Rec40 *)gShopStageTileLayout)[i].x,
                                   ((Rec40 *)gShopStageTileLayout)[i].y);
        AddDisplayChild(&scene->stageList, (u8 *)scene->stageMarks + off);
    }
    scene->stageList.receiver = RECEIVER;

    /* Stages 18-21 are there when stageState[18] is set (0x021a4d24 +
     * 0xA94 = SaveRecord + 0x2A94) and SaveRecord.flags (+ 0xB2C) has bit
     * 0x20000. Without them stages 0-8 and tile 24 move 16 pixels right,
     * 9-17 and tile 23 16 pixels left, and 18-21 and tile 25 are hidden. */
    if (gSaveRecord2000[0xa94] != 0 && (*(u32 *)(gSaveRecord2000 + 0xb2c) & 0x20000) != 0)
        flag = 1;
    else
        flag = 0;
    ((ShopFlag2Bits *)&scene->flags2)->lastStages = flag;
    if (((ShopFlag2Bits *)&scene->flags2)->lastStages == 0) {
        for (s32 i = 0; i <= 8; i++) {
            scene->stageTiles[i].x += 0x10;
            scene->stageMarks[i].x += 0x10;
        }
        scene->stageTiles[24].x += 0x10;
        for (s32 i = 9; i <= 0x11; i++) {
            scene->stageTiles[i].x -= 0x10;
            scene->stageMarks[i].x -= 0x10;
        }
        scene->stageTiles[23].x -= 0x10;
        for (s32 i = 0x12; i <= 0x15; i++) {
            SetControlVisibility(&scene->stageTiles[i], 0);
            scene->stageTiles[i].y -= 0xc0;
            SetControlVisibility(&scene->stageMarks[i], 0);
            scene->stageMarks[i].y -= 0xc0;
        }
        SetControlVisibility(&scene->stageTiles[25], 0);
        scene->stageTiles[25].y -= 0xc0;
    }

    ATTACH(scene->dialogList, scene->dialogSprites, target_021f070c, 6, scene->spriteSets[0]);
    scene->dialogList.receiver = RECEIVER;
    /* The shelf, drawn with sprite set 2 (ShopO_Shelf). */
    LoadShelf(&scene->shelf, scene->spriteSets[2].cells, scene->spriteSets[2].animations, 0x300);
    *(u8 **)&scene->shelf.list.receiver = RECEIVER;
    STEP(scene->shelf.onLoadStart, SHOP_STEP_PREPARE_PANEL);
    STEP(scene->shelf.onPageChange, SHOP_STEP_SELECTED_MESSAGE);
    STEP(scene->shelf.onLoaded, SHOP_STEP_AVAILABLE_CONTROLS);
    STEP(scene->shelf.onDrop, SHOP_STEP_RECORD_ACTIONS);
    scene->shelf.showSlotMark = target_021a2b68;

    ATTACH(scene->panelList, scene->panelSprites, target_021f014c, 2, scene->spriteSets[0]);
    scene->panelList.receiver = RECEIVER;
    SetSlideOutUp(&scene->panelSprites[1], 0x20);

    ATTACH(scene->pairList, scene->pairSprites, target_021f01cc, 2, scene->spriteSets[0]);
    scene->pairList.receiver = RECEIVER;
    SetSlideInFromLeft(&scene->pairSprites[0], 0x30);
    SetSlideInFromRight(&scene->pairSprites[1], 0x30);

    ATTACH(scene->actionList, scene->actionButtons, target_021ed51c, 2, scene->spriteSets[0]);
    scene->actionList.receiver = RECEIVER;
    SetSlideInFromLeft(&scene->actionButtons[0], 0x3a);
    SetSlideInFromRight(&scene->actionButtons[1], 0x3a);

    ATTACH(scene->secondaryActionList, scene->secondaryActionButtons, target_021f060c, 4,
           scene->spriteSets[0]);
    scene->secondaryActionList.receiver = RECEIVER;
    SetSlideInFromBottom(&scene->secondaryActionButtons[1], 0x20);
    SetSlideInFromBottom(&scene->secondaryActionButtons[2], 0x20);
    SetSlideInFromBottom(&scene->secondaryActionButtons[3], 0x20);

    if (gShopEntryMode != 1 && gShopEntryMode == 2) {
        SetControlVisibility(&scene->homeSprites[2], 0);
        SetControlVisibility(&scene->homeSprites[3], 0);
        SetControlVisibility(&scene->homeSprites[7], 0);
        SetControlVisibility(&scene->homeSprites[8], 0);
    }

    SetSpriteAnimParams(&scene->promptSprite, scene->spriteSets[0].cells,
                        scene->spriteSets[0].animations, 0);
    scene->promptSprite.sprite.x = 0x80;
    scene->promptSprite.sprite.y = 0x74;
    scene->promptSprite.sprite.receiver = RECEIVER;
    STEP(scene->promptSprite.sprite.done, SHOP_STEP_FINISH_ROUND);
    SetControlVisibility(&scene->promptSprite, 0);
    scene->pageWidget.receiver = RECEIVER;
    scene->slotWidget.receiver = RECEIVER;

    ADDOBJ(scene->homeList);
    ADDOBJ(scene->categoryList);
    ADDOBJ(scene->optionList);
    ADDOBJ(scene->list6954);
    ADDOBJ(scene->tabList);
    ADDOBJ(scene->entryList);
    ADDOBJ(scene->stageList);
    ADDOBJ(scene->panelList);
    ADDOBJ(scene->list275C);
    ADDOBJ(scene->widget3DC4);
    ADDOBJ(scene->statList);
    ADDOBJ(scene->scoreList);
    ADDOBJ(scene->itemPanel);
    ADDOBJ(scene->stagePlate);
    ADDOBJ(scene->shelf);
    ADDOBJ(scene->pairList);
    ADDOBJ(scene->actionList);
    ADDOBJ(scene->secondaryActionList);
    ADDOBJ(scene->list17828);
    ADDOBJ(scene->slideList);
    ADDOBJ(scene->pageWidget);
    ADDOBJ(scene->slotWidget);
    ADDOBJ(scene->keyboard);
    ADDOBJ(scene->promptSprite);
    ADDOBJ(scene->base.promptList);
    ADDOBJ(scene->dialogList);
    ADDOBJ(scene->sprite22168);
    ADDOBJ(scene->base.panel);
    ADDOBJ(scene->textWidget);
    ADDOBJ(scene->fade);
    ADDOBJ(scene->script);

    HideShopControls(scene);
    scene->fade.receiver = RECEIVER;
    scene->fade.flag21 = 1;
    LoadMessageWindowThunk(scene->base.messageWindow);
    OpenMessageWindow(scene->base.messageWindow, 0x18);
    FillTilemapRange(&gSubBg2, 0);

    /* Draws the message bar's text with main layer 4 settings, then puts
     * the old value back. */
    saved = gScreens[SCREEN_MAIN].unknown60;
    gScreens[SCREEN_MAIN].unknown60 = 4;
    ApplyDisplaySettings(gScreens);
    SetupHelpTextLayer(scene->base.helpText, 0x17, 1, gFont, 2, 0x15);
    gBgLayers[3].visible = 1;
    scene->base.helpText[0x2334 - 0x22e4] = 1;
    SetHelpTextAndRestart(scene->base.helpText, 0);
    gScreens[SCREEN_MAIN].unknown60 = saved;
    ApplyDisplaySettings(gScreens);

    ((ShopFlagBits *)&scene->flags)->bit5 = 1;
    ((ShopFlagBits *)&scene->flags)->badgeShown = 0;
    ((ShopFlagBits *)&scene->flags)->statsShown = 0;
    scene->panelDelay = 0;
    scene->scoreDelay = 0;
    scene->flags = (u8)(scene->flags | SHOP_FLAG_04);
    HideMask(&scene->textWidget);
    *(u8 **)&scene->textWidget.receiver = RECEIVER;

    /* With a tutorial script ready: the tutorial's sprite and control,
     * pointed at the controls it shows. */
    if (ResumeTutorialScript(scene->script) != 0) {
        u8 *obj;
        SetUpSceneBalloon(scene);
        SetSpriteAnimParams(&scene->sprite22168, scene->spriteSets[0].cells,
                            scene->spriteSets[0].animations, 0);
        obj = (u8 *)&scene->sprite22168;
        (*(VFn2 *)(*(u8 **)obj + 0x38))(obj, SetUpShopScene_data_021ed484, RECEIVER);
        SetControlVisibility(&scene->sprite22168, 0);
        *((u8 *)&scene->sprite22168 + 0x18) = 1;
        SetUpEventProcSprite(scene->script, scene->spriteSets[0].cells,
                             scene->spriteSets[0].animations, 0, 0x71);
        *(u8 **)(scene->script + 0x58) = RECEIVER;
        *(void **)(scene->script + 0x118) = &scene->fade;
        *(void **)(scene->script + 0x11c) = scene->base.panel;
        *(void **)(scene->script + 0x120) = &scene->sprite22168;
        *(void **)(scene->script + 0x124) = &scene->textWidget;
        *(void **)(scene->script + 0x114) = &scene->base.promptList;
        *(void **)(scene->script + 0x110) = &scene->windowTilemap;
        *(u16 *)(scene->script + 0xd8) = 0x300;
        STEP(*(SceneCallback *)(scene->script + 0x2e8), 60); /* RequestModeAfterScript */
        STEP(*(SceneCallback *)(scene->script + 0x2f0), 8);  /* ReplaceModeAfterScript */
        ((SceneVirtuals *)scene)->showEditorPanel();
    }

    StartMenuZoom(scene, SHOP_ZOOM_1X, SHOP_ZOOM_1X, 1);
    if (gShopEntryMode != 1) {
        if (target_021a2b68 != 0 && gShopView == SHOP_VIEW_SHELF) {
            target_0219f010[0xd3] = 1;
            *(u32 *)(target_0219f010 + 0xd4) = 0;
        }
        LoadScreenSoundGroup(gSound, 0xc);
        PlayMusicOnce(gSound, 0x151);
    } else {
        LoadScreenSoundGroup(gSound, 0x14);
        PlayMusicOnce(gSound, 0x170);
    }
}
