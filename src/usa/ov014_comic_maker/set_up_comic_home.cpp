#include "wwdiy/comic_home.h"
#include "wwdiy/decls/main_menu_ui.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null; &home->base.control compiles differently. */
struct SceneHead {
    u8 pad[0x38];
};
struct SceneControlBase {
    u8 entry;
};
struct ComicScene : SceneHead, SceneControlBase {};
typedef void (ComicScene::*ComicStep)();
typedef void (SceneControlBase::*ControlStep)();
#define RECEIVER(home) ((u8 *)static_cast<SceneControlBase *>((ComicScene *)(home)))
/* Entry `index` of gComicHomeCallbacks as a callback of the control base. */
#define COMIC_CALLBACK(index) static_cast<ControlStep>(((ComicStep *)gComicHomeCallbacks)[index])

/* The scene's virtual functions; 16 is called here, probably to put the bar
 * at the top away at once (14 and 15 move it out and back). */
struct ComicVirtuals {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void hideHeader();
};

/* The callees are declared with their own result types: a result that is
 * thrown away still changes the order of the instructions after the call. */
extern "C" {
void ReleaseComicHomeResources(...), InitializeScenePromptControls(...), LoadMessageBank(...),
    ResetScreenSettings(...), ApplyDisplaySettings(...), SetRomDirectory(...),
    LoadPaletteFileForTarget(...), LoadCharacterGraphicsFile(...), LoadObjCharFile(...),
    InitCanvasSurface(...), ResetBackgroundLayers(...), AllocateTilemapCells(...),
    ClearAllBgLayers(...), LoadScreenTilemap(...), ClearVramTile(...),
    AttachSpriteWidgetToVector(...), SetEntryAnimation(...), MoveLeftThen(...),
    SetSpriteAnimationIndex(...), AddRadioButtonArray(...), SetUpSceneBalloon(...),
    SetSpriteAnimParams(...), SetControlVisibility(...),
    SetUpEventProcSprite(...), StartSceneHelpText(...), SetRadioChangeHandler(...),
    SelectRadioButton(...), DrawComicTitle(...), PlayMotionWithCallback(...),
    JumpObjectMotionToEnd(...), PlayMusicOnce(...);
s32 LoadCanvasCharFileWithFormat(...), LoadCellBankFile(...), LoadAnimationBankFile(...),
    AddDisplayChild(...), GetMessageString(...), LoadKeyboard(...),
    DrawComicPanelThumbnails(...), ChooseComicPanel(...), ShowComicHomeTab(...),
    HideHelpTextLayer(...), LoadScreenSoundGroup(...);

extern SceneCallback gNoCallback;
extern u8 gSound[];
extern u8 gMessageBank[];
extern BgLayer gBgLayers[], gSubBg1;
extern ScreenSettings gScreens[];
extern s32 gComicHomeTab, gComicGuidePose, gEditLock, gComicSelectedPanel;
extern u8 gComicHomeCallbacks[], gSaveManagerHigh[];
/* The tabs' background files: gComicHomeCallbacks[COMIC_CB_TAB_BACKGROUNDS]. */
extern void *gComicTabBackgroundFiles[];
/* Layout tables of the sprite arrays (ArrangementLayout records of
 * wwdiy/music_editor.h, 0x40 bytes each). */
extern u8 gComicGuideLayout[], gComicScriptSpriteLayout[], gComicTabLayouts[], gComicHeaderLayouts[],
    gComicEmptyLayouts[], gComicCopyLayouts[], gComicTitleLayouts[], gComicPanelButtonLayouts[],
    gComicMenuLayouts[], gComicPanelLayouts[], gComicImportLayouts[];
extern u8 str_Menu_MTH[], str_MTHB_NCLR[], str_MTHO_NCLR[], str_MTHB_NCGR_P[], str_MTHO_NCGR_P[],
    str_MTHCanvas_NSCR[], str_MTH_NCER[], str_MTH_NANR[], str_Menu_Misc_ov014[];
extern const u8 str_MBaseBWindow0_NCGR_ov014[], str_MBaseWindow1_NSCR_ov014[],
    str_MBaseWindow2_NSCR_ov014[];
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(s32 *)((u8 *)&(screen) + (offset)))
#define SCREEN_LAYER_BG1 0x02
#define GRAPHICS_BOTH_ENGINES (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE)
#define COMIC_PROMPT_BANK 0x1a
#define COMIC_HOME_SOUNDS 0x18
#define COMIC_HOME_MUSIC 0x163

/* Attaches a sprite array to its list with its layout table. */
#define ATTACH_SPRITES(list, array, layouts, count)                                              \
    AttachSpriteWidgetToVector(&home->list, array, layouts, count, RECEIVER(home),               \
                               home->sprites.cells, home->sprites.animations, 0);                \
    home->list.receiver = RECEIVER(home)

#pragma always_inline on
/* Puts the title keyboard, its background and the saving window away. */
static inline void HidePromptParts(ComicHome *home, int visible) {
    home->keyboard.allowBlank = visible;
    SetSpriteAnimationIndex(home->keyboard.cancelButton.image, home->keyboard.cancelAnimation = 2);
    SetControlVisibility(&home->keyboard, visible);
    SetControlVisibility(home->base.widgets, visible);
    SetSpriteAnimParams(&home->savingWindow, home->sprites.cells, home->sprites.animations, visible);
}

/* Builds the comic maker's home screen: loads the pictures and messages of
 * both screens, attaches its lists and sprites to their layout tables and
 * draws the thumbnails of the comic's panels. */
extern "C" void SetUpComicHome(ComicHome *home) {
    ReleaseComicHomeResources(home);
    InitializeScenePromptControls(home);
    LoadMessageBank(gMessageBank, COMIC_PROMPT_BANK);
    LoadMessageBank(gMessageBank, COMIC_HELP_BANK);
    ScreenSettings *screens = gScreens;
    ResetScreenSettings(screens);
    SCREEN_WORD(screens[SCREEN_SUB], 0x08) = 0;
    screens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG1 | SCREEN_LAYER_OBJ;
    if (gEditLock == COMIC_EDIT_READ_ONLY)
        screens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    SCREEN_WORD(screens[SCREEN_SUB], 0x68) = 1;
    SCREEN_WORD(screens[SCREEN_SUB], 0x24) = 1;
    screens[SCREEN_SUB].bg1CharBase = 4;
    screens[SCREEN_SUB].bg3CharBase = 5;
    SCREEN_WORD(screens[SCREEN_MAIN], 0x04) = 0;
    screens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG1 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
    screens[SCREEN_MAIN].bg2CharBase = 3;
    ApplyDisplaySettings(screens);

    SetRomDirectory(str_Menu_MTH);
    LoadPaletteFileForTarget(gPalettes, GRAPHICS_BOTH_ENGINES | GRAPHICS_BG, str_MTHB_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, GRAPHICS_BOTH_ENGINES | GRAPHICS_OBJ, str_MTHO_NCLR, 0);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, str_MTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, str_MTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, str_MTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, str_MTHB_NCGR_P, 0, 1);
    LoadObjCharFile(GRAPHICS_BOTH_ENGINES, str_MTHO_NCGR_P, 0, 1);

    /* The chosen panel at full size, and the four thumbnails. */
    InitCanvasSurface(&home->preview, 24, 16);
    home->preview.format = 0;
    for (int panel = 0; panel < COMIC_HOME_PANELS; panel++) {
        InitCanvasSurface(&home->thumbnails[panel], 8, 8);
        home->thumbnails[panel].format = 0;
    }

    ResetBackgroundLayers(gBgLayers);
    AllocateTilemapCells(&gSubBg1, 3);
    ClearAllBgLayers(gBgLayers);
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    gBgLayers[7].visible = 1;
    gBgLayers[0].visible = 1;
    gBgLayers[1].visible = 1;
    gBgLayers[2].visible = 1;
    LoadScreenTilemap(home->previewFrame, str_MTHCanvas_NSCR, 0, 0);
    for (int tab = 0; tab < COMIC_HOME_TABS; tab++)
        LoadScreenTilemap(home->tabBackgrounds[tab], gComicTabBackgroundFiles[tab], 0, 0);
    home->sprites.files[0] = (void *)LoadCellBankFile(&home->sprites.cells, str_MTH_NCER, 0);
    home->sprites.files[1] = (void *)LoadAnimationBankFile(&home->sprites.animations, str_MTH_NANR, 0);
    SetRomDirectory(str_Menu_Misc_ov014);
    LoadCanvasCharFileWithFormat(&home->windowImage, str_MBaseBWindow0_NCGR_ov014, 0, 0);
    LoadScreenTilemap(home->windowFrame, str_MBaseWindow1_NSCR_ov014, 0, 0);
    LoadScreenTilemap(home->windowFrameAlt, str_MBaseWindow2_NSCR_ov014, 0, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);

    /* The bar at the top: the lock and the slot of the comic. */
    ATTACH_SPRITES(headerList, home->headerSprites, gComicHeaderLayouts, COMIC_HEADER_SPRITES);
    SetEntryAnimation(&home->headerSprites[COMIC_HEADER_LOCK], 0, gEditLock);
    s32 lock = gEditLock;
    if (lock == COMIC_EDIT_FREE || lock == COMIC_EDIT_4)
        SetEntryAnimation(&home->headerSprites[COMIC_HEADER_SLOT], 0,
                          *(s32 *)(gSaveManagerHigh + SAVE_HIGH_COMIC_PAIR_SLOT));
    else
        SetEntryAnimation(&home->headerSprites[COMIC_HEADER_SLOT], 0, 2);

    /* The guide walks in. */
    ATTACH_SPRITES(guideList, &home->guide, gComicGuideLayout, 1);
    MoveLeftThen(&home->guide, 72, 8, RECEIVER(home), COMIC_CALLBACK(COMIC_CB_GUIDE_ARRIVED));
    SetSpriteAnimationIndex(home->guide.image, (s16)(gComicGuidePose + COMIC_GUIDE_ANIMATION));

    AddRadioButtonArray(&home->tabGroup, home->tabs, gComicTabLayouts, COMIC_HOME_TABS, RECEIVER(home),
                        home->sprites.cells, home->sprites.animations, 0);
    ATTACH_SPRITES(menuList, home->menuButtons, gComicMenuLayouts, COMIC_MENU_BUTTONS);
    ATTACH_SPRITES(emptyList, home->emptyButtons, gComicEmptyLayouts, 2);
    ATTACH_SPRITES(panelButtonList, home->panelButtons, gComicPanelButtonLayouts, 3);
    ATTACH_SPRITES(copyList, home->copyButtons, gComicCopyLayouts, 2);
    ATTACH_SPRITES(panelList, home->panelSprites, gComicPanelLayouts, COMIC_PANEL_SPRITES);
    ATTACH_SPRITES(titleList, home->titleSprites, gComicTitleLayouts, 2);
    ATTACH_SPRITES(importList, home->importSprites, gComicImportLayouts, COMIC_IMPORT_SPRITES);
    home->importSprites[COMIC_CURSOR].id = 0;

    AddDisplayChild(&home->base.control, &home->tabGroup);
    AddDisplayChild(&home->base.control, &home->menuList);
    AddDisplayChild(&home->base.control, &home->emptyList);
    AddDisplayChild(&home->base.control, &home->panelButtonList);
    AddDisplayChild(&home->base.control, &home->copyList);
    AddDisplayChild(&home->base.control, &home->panelList);
    AddDisplayChild(&home->base.control, &home->titleList);
    AddDisplayChild(&home->base.control, &home->importList);
    AddDisplayChild(&home->base.control, &home->guideList);
    AddDisplayChild(&home->base.control, &home->headerList);
    AddDisplayChild(&home->base.control, &home->savingWindow);
    AddDisplayChild(&home->base.control, home->base.widgets);
    AddDisplayChild(&home->base.control, &home->keyboard);
    AddDisplayChild(&home->base.control, &home->base.promptList);
    AddDisplayChild(&home->base.control, &home->scriptSprite);
    AddDisplayChild(&home->base.control, home->base.panel);
    AddDisplayChild(&home->base.control, &home->scriptText);
    AddDisplayChild(&home->base.control, &home->fade);
    AddDisplayChild(&home->base.control, &home->script);

    if (ResumeTutorialScript(&home->script)) {
        SetUpSceneBalloon(home);
        HideMask(&home->scriptText);
        home->scriptText.receiver = RECEIVER(home);
        SetSpriteAnimParams(&home->scriptSprite, home->sprites.cells, home->sprites.animations, 0);
        MenuSprite *sprite = &home->scriptSprite;
        /* Virtual function 14 attaches the sprite to its layout. */
        (*(void (**)(void *, void *, void *))(*(u8 **)sprite + 0x38))(sprite, gComicScriptSpriteLayout,
                                                                      RECEIVER(home));
        SetControlVisibility(&home->scriptSprite, 0);
        home->scriptSprite.order = 1;
        SetUpEventProcSprite(&home->script, home->sprites.cells, home->sprites.animations, 0, 0x53);
        home->script.receiver = RECEIVER(home);
        home->script.fade = &home->fade;
        home->script.panel = home->base.panel;
        home->script.sprite = &home->scriptSprite;
        home->script.text = &home->scriptText;
        home->script.promptList = &home->base.promptList;
        home->script.windowFrame = home->windowFrame;
        home->script.unknownD8 = 0x280;
    }

    StartSceneHelpText(home, GetMessageString(gMessageBank, COMIC_MSG_HELP_PANELS));
    COMIC_HELP(home)->changed = 1;
    home->keyboard.list.receiver = RECEIVER(home);
    LoadKeyboard(&home->keyboard, 880, 9, 104, 52);
    HidePromptParts(home, 0);
    home->savingWindow.sprite.x = 128;
    home->savingWindow.sprite.y = 108;
    home->savingWindow.sprite.receiver = RECEIVER(home);
    SetControlVisibility(&home->savingWindow, 0);
    home->fade.receiver = RECEIVER(home);
    home->fade.flag21 = 1;

    SetRadioChangeHandler(&home->tabGroup, RECEIVER(home), COMIC_CALLBACK(COMIC_CB_SWITCH_TAB));
    SelectRadioButton(&home->tabGroup, (s16)gComicHomeTab);
    DrawComicTitle(home);
    DrawComicPanelThumbnails(home);
    ChooseComicPanel(home, gComicSelectedPanel);
    ShowComicHomeTab(home);
    if (gEditLock == COMIC_EDIT_3) {
        /* Straight to the picture: no bar, no help, the guide in place. */
        ((ComicVirtuals *)home)->hideHeader();
        HideHelpTextLayer(home);
        PlayMotionWithCallback(&home->guide, 0, gNoCallback);
        JumpObjectMotionToEnd(&home->guide);
    }

    LoadScreenSoundGroup(gSound, COMIC_HOME_SOUNDS);
    if (IsSaveFlag2ClearOrEditLocked())
        PlayMusicOnce(gSound, COMIC_HOME_MUSIC);
}
