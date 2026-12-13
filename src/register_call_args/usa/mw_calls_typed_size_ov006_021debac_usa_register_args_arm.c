/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitFactoryDisplay ov006_021debac_usa_register_args
#define AttachChildToVector_02010eb0 target_02010eb0
#define gBgLayers target_021a0ad0
#define SetControlVisibility target_0200ea20
#define AttachSpriteWidgetToVector target_020114b0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define gScreens target_020c94f4
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define StartScreenFadeOnce target_02005f30
#define AllocateTileBuffer target_02008d08
#define FillTilemapRange target_02008e20
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define SetSpriteAnimParams target_020118bc
#define InitMicSampler target_02018318
#define InitializeScenePromptControls target_02035678
#define InitSceneFadeAnimation target_02039948
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define CallLoadCanvasTextScreen target_02043688
#define OpenMessageWindow target_02043aa0
#define ReleaseFactoryResources target_021df3d4
#define gPalettes target_021a0a6c
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/factory_settings.h"
#include "wwdiy/save.h"
typedef unsigned char u8;

/* The display settings of both screens as this function sets them up:
 * gScreens (wwdiy/scene.h) with the words it stores named after their
 * offsets. */
typedef struct ScreenSetup {
    int unknown00;
    int unknown04;
    int unknown08;
    int unknown0C;
    int layers;                    /* 0x10 ScreenSettings.layers */
    int unknown14;
    int pad18[2];
    int unknown20;
    int unknown24;
    int pad28[2];
    int unknown30;
    int unknown34;
    int pad38[4];
    int unknown48;
    int unknown4C;
    int unknown50;
    int pad54[3];
    int unknown60;
    int unknown64;
    int unknown68;
    int unknown6C;
    int unknown70;
    int pad74[(0x128 - 0x74) / 4];
} ScreenSetup;
FACTORY_CHECK(sizeof(ScreenSetup) == sizeof(ScreenSettings));
FACTORY_FIELD(ScreenSetup, unknown70, 0x70);
#define gScreenSetup ((ScreenSetup *)gScreens)

/* data_020ca010, the sound manager. */
extern u8 target_020ca010[];
extern SaveManager gSaveManager;
extern u8 gSaveRecord2000[];
extern u8 gMessageBank[];
/* File names (data_ov006_021e20..): */
extern u8 target_021e2064[];       /* "Menu/Factory" */
extern u8 target_021e2074[];       /* "FactB.NCLR" */
extern u8 target_021e2080[];       /* "FactO.NCLR" */
extern u8 target_021e208c[];       /* "FactBB.NCGR.P" */
extern u8 target_021e209c[];       /* "FactBT.NCGR.P" */
extern u8 target_021e20ac[];       /* "FactO.NCGR.P" */
extern u8 target_021e20bc[];       /* "FactMenuB.NSCR" */
extern u8 target_021e20cc[];       /* "FactO.NCER" */
extern u8 target_021e20d8[];       /* "FactO.NANR" */
extern u8 target_021e20e4[];       /* "Menu/Misc" */
extern u8 target_021e20f0[];       /* "MBaseBWindow0.NCGR" */
extern u8 target_021e2104[];       /* "MBaseWindow1.NSCR" */
extern u8 target_021e2118[];       /* "MBaseWindow2.NSCR" */
/* Layout tables (FactoryLayout records) of the sprite arrays: */
extern FactoryLayout target_021e136c[];    /* micMeter */
extern FactoryLayout target_021e13ac[];    /* titleSprites */
extern FactoryLayout target_021e146c[];    /* brandSprites */
extern FactoryLayout target_021e1a2c[];    /* soundOptions */
extern FactoryLayout target_021e1aec[];    /* eraseSprites */
extern FactoryLayout target_021e1da4[];    /* buttons */
extern FactoryLayout target_021e1ea4[];    /* menuItems */
int LoadCanvasCharFileWithFormat(CanvasSurface *, u8 *, int, int);
int CheckFileExistsWhenIdle(u8 *, int);
void *LoadAndRegisterPaletteFile(int *, u8 *, int);
void *LoadAndRegisterTextureFile(int *, u8 *, int);
void LoadTwoResources(u8 *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void StartScreenFadeOnce(u8 *, int);
void LoadBackgroundDefault(PaletteBuffer *, int, u8 *, int);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void AllocateTileBuffer(BgLayer *, unsigned);
void FillTilemapRange(BgLayer *, unsigned short);
void LoadScreenTilemap(void *, u8 *, int, int);
void ResetBackgroundLayers(BgLayer *);
void ReloadBackgroundPalettes(BgLayer *);
void SetSpriteAnimationIndex(void *, short);
void LoadSceneCharResource(int, u8 *, int, int);
void LoadMessageBank(u8 *, int);
void SetControlVisibility(void *, int);
void AttachChildToVector_02010eb0(SceneList *, void *);
void AttachSpriteWidgetToVector(SceneList *, FactorySprite *, FactoryLayout *, int, void *receiver,
                                int palette, int characters, int);
void SetSpriteAnimParams(MenuPromptSprite *, int, int, int);
void InitMicSampler(FactoryMicInput *);
void InitializeScenePromptControls(FactoryScene *);
void InitSceneFadeAnimation(FactorySprite *);
void LoadKeyboard(Keyboard *, int, int, int, int);
void ShowKeyboardRandomButton(Keyboard *, int);
void CallLoadCanvasTextScreen(void *);
void OpenMessageWindow(void *, int);
void ReleaseFactoryResources(FactoryScene *);

/* The scene's control, the receiver of every callback, from the scene: a
 * C++ conversion to a base class, so a null scene gives null. Written as
 * an assignment and an if (a GNU statement expression), the shape the
 * retail code has; the ?: form compiles differently. */
#define CONTROL_OF(scene) ({     void *control_ = (scene);     if ((scene) != 0) {         control_ = &(scene)->base.control;     }     control_; })

/* Builds the screen: frees what was loaded, sets up both screens' display
 * settings and BG layers, loads the Factory graphics (palettes, BG
 * characters, the menu tilemap on sub BG0 and main BG0, the sprite cells
 * and animations) and the prompt window graphics from Menu/Misc. It then
 * attaches the sprite arrays to their lists, hides the menu items the save
 * has not unlocked (moving the selection off them), attaches everything to
 * the scene control, sets up the keyboard, the prompt sprite, the fade and
 * the microphone, and starts the message bar and the screen fade. */
void InitFactoryDisplay(FactoryScene *scene) {
    ReleaseFactoryResources(scene);
    InitializeScenePromptControls(scene);
    LoadMessageBank(gMessageBank, FACTORY_MESSAGE_BANK);
    ResetScreenSettings(gScreens);
    gScreenSetup[SCREEN_SUB].unknown08 = 1;
    gScreenSetup[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
    gScreenSetup[SCREEN_SUB].unknown6C = 0;
    gScreenSetup[SCREEN_SUB].unknown68 = 1;
    gScreenSetup[SCREEN_SUB].unknown70 = 2;
    gScreenSetup[SCREEN_SUB].unknown64 = 3;
    gScreenSetup[SCREEN_SUB].unknown14 = 0;
    gScreenSetup[SCREEN_SUB].unknown24 = 1;
    gScreenSetup[SCREEN_SUB].unknown34 = 0;
    gScreenSetup[SCREEN_SUB].unknown50 = 1;
    gScreenSetup[SCREEN_SUB].unknown20 = 1;
    gScreenSetup[SCREEN_SUB].unknown30 = 5;
    gScreenSetup[SCREEN_SUB].unknown48 = 3;
    gScreenSetup[SCREEN_SUB].unknown60 = 7;
    gScreenSetup[SCREEN_MAIN].unknown04 = 0;
    gScreenSetup[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | FACTORY_LAYER_BG1 | SCREEN_LAYER_OBJ;
    gScreenSetup[SCREEN_MAIN].unknown68 = 0;
    gScreenSetup[SCREEN_MAIN].unknown70 = 1;
    gScreenSetup[SCREEN_MAIN].unknown6C = 2;
    gScreenSetup[SCREEN_MAIN].unknown64 = 3;
    gScreenSetup[SCREEN_MAIN].unknown14 = 0;
    gScreenSetup[SCREEN_MAIN].unknown24 = 0;
    gScreenSetup[SCREEN_MAIN].unknown34 = 0;
    gScreenSetup[SCREEN_MAIN].unknown4C = 0;
    gScreenSetup[SCREEN_MAIN].unknown20 = 1;
    gScreenSetup[SCREEN_MAIN].unknown30 = 6;
    gScreenSetup[SCREEN_MAIN].unknown48 = 3;
    gScreenSetup[SCREEN_MAIN].unknown60 = 1;
    ApplyDisplaySettings(gScreens);
    LoadTwoResources(target_021e2064);
    LoadBackgroundDefault(gPalettes, 0x34, target_021e2074, 0);
    LoadBackgroundDefault(gPalettes, 0x38, target_021e2080, 0);
    LoadCharacterGraphicsFile(0x14, target_021e208c, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021e208c, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021e208c, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e209c, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021e209c, 0, 1);
    LoadSceneCharResource(0x30, target_021e20ac, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    AllocateTileBuffer(&gSubBg1, 3U);
    ReloadBackgroundPalettes(gBgLayers);
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    gBgLayers[6].visible = 1;
    gBgLayers[0].visible = 1;
    gBgLayers[1].visible = 1;
    gBgLayers[2].visible = 1;
    gBgLayers[3].visible = 1;
    LoadScreenTilemap(&gSubBg0, target_021e20bc, 0, 0);
    LoadScreenTilemap(gBgLayers, target_021e20bc, 0, 0);
    scene->sprites.files[0] = LoadAndRegisterPaletteFile(&scene->sprites.palette, target_021e20cc, 0);
    scene->sprites.files[1] = LoadAndRegisterTextureFile(&scene->sprites.characters, target_021e20d8, 0);
    LoadTwoResources(target_021e20e4);
    LoadCanvasCharFileWithFormat(&scene->windowImage, target_021e20f0, 0, 0);
    LoadScreenTilemap(scene->windowFrames[0], target_021e2104, 0, 0);
    LoadScreenTilemap(scene->windowFrames[1], target_021e2118, 0, 0);

    AttachSpriteWidgetToVector(&scene->titleList, scene->titleSprites, target_021e13ac, 3,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->titleList.receiver = CONTROL_OF(scene);
    InitSceneFadeAnimation(scene->titleSprites);
    AttachSpriteWidgetToVector(&scene->brandList, scene->brandSprites, target_021e146c, 6,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->brandList.receiver = CONTROL_OF(scene);
    AttachSpriteWidgetToVector(&scene->micList, &scene->micMeter, target_021e136c, 1,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->micList.receiver = CONTROL_OF(scene);
    AttachSpriteWidgetToVector(&scene->menuList, scene->menuItems, target_021e1ea4, 7,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->menuList.receiver = CONTROL_OF(scene);
    if (gSaveRecord2000[FACTORY_SAVE_UNLOCK_0] == 0) {
        SetControlVisibility(&scene->menuItems[FACTORY_ITEM_NAME], 0);
        scene->menuItem = FACTORY_ITEM_BRAND;
    }
    if (gSaveManager.record.unknown06b6 == 0) {
        SetControlVisibility(&scene->menuItems[FACTORY_ITEM_BRAND], 0);
        if (scene->menuItem == FACTORY_ITEM_BRAND) {
            scene->menuItem = FACTORY_ITEM_SOUND;
        }
    }
    if (gSaveRecord2000[FACTORY_SAVE_PROGRESS_8] == 0) {
        SetControlVisibility(&scene->menuItems[FACTORY_ITEM_MODE_32], 0);
    }
    AttachSpriteWidgetToVector(&scene->soundList, scene->soundOptions, target_021e1a2c, 3,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->soundList.receiver = CONTROL_OF(scene);
    scene->soundMode = scene->savedSoundMode != 0 ? 1 : 0;
    AttachSpriteWidgetToVector(&scene->eraseList, scene->eraseSprites, target_021e1aec, 3,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->eraseList.receiver = CONTROL_OF(scene);
    SetControlVisibility(&scene->eraseList, 0);
    AttachSpriteWidgetToVector(&scene->buttonList, scene->buttons, target_021e1da4, 4,
                               CONTROL_OF(scene), scene->sprites.palette, scene->sprites.characters, 0);
    scene->buttonList.receiver = CONTROL_OF(scene);

    AttachChildToVector_02010eb0(&scene->base.control, &scene->menuList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->brandList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->soundList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->micList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->buttonList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->titleList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->widget51E0);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->base.widgets[0]);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->keyboard);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->promptSprite);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->base.promptList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->eraseList);
    AttachChildToVector_02010eb0(&scene->base.control, &scene->fade);

    scene->keyboard.list.receiver = CONTROL_OF(scene);
    LoadKeyboard(&scene->keyboard, 0x370, 9, 0x68, 0x34);
    scene->keyboard.allowBlank = 0;
    ShowKeyboardRandomButton(&scene->keyboard, 1);
    scene->keyboard.cancelAnimation = 2;
    SetSpriteAnimationIndex(scene->keyboard.cancelButton.image, 2);
    SetControlVisibility(&scene->keyboard, 0);
    SetControlVisibility(&scene->base.widgets[0], 0);
    SetSpriteAnimParams(&scene->promptSprite, scene->sprites.palette, scene->sprites.characters, 0);
    scene->promptSprite.sprite.x = 0x80;
    scene->promptSprite.sprite.y = 0x74;
    scene->promptSprite.sprite.receiver = CONTROL_OF(scene);
    SetControlVisibility(&scene->promptSprite, 0);
    scene->fade.receiver = CONTROL_OF(scene);
    scene->fade.flag21 = 1;
    InitMicSampler(&scene->micInput);
    CallLoadCanvasTextScreen(scene->base.messageWindow);
    OpenMessageWindow(scene->base.messageWindow, FACTORY_MESSAGE_BANK);
    FillTilemapRange(&gSubBg2, 0U);
    CheckFileExistsWhenIdle(target_020ca010, 0x13);
    StartScreenFadeOnce(target_020ca010, 0x160);
}
