#include "wwdiy/play_stage.h"
#include "wwdiy/scene.h"
#include "wwdiy/ship_screen.h"
#include "wwdiy/save_access.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct ShipScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (ShipScene::*ShipStep)();
#define RECEIVER(ship) static_cast<SceneControlBase *>((ShipScene *)(ship))
/* An entry of gShipCallbacks (enum ShipCallback) for the scene's control. */
#define SHIP_STEP(index) static_cast<ControlStep>(((ShipStep *)gShipCallbacks)[index])

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
  u16 character : 12, palette : 4;
};

/* The first virtual functions of the sprites. */
struct SpriteVirtuals {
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
  /* Applies a row of a layout table. */
  virtual void attach(void *layout, void *receiver);
};

extern "C" {
void ReleaseShipScreenResources(ShipScreen *);
void InitializeScenePromptControls(ShipScreen *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void AttachSpriteWidgetToVector(ShipList *, ShipSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void SetEntryAnimation(ShipSprite *, int animation, int frame);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int);
void AllocateTilemapCells(BgLayer *, unsigned size);
void ClearAllBgLayers(BgLayer *);
void CopyWholeTilemap(BgLayer *, int, void *tilemap);
void LoadCanvasCharFileWithFormat(CanvasSurface *, void *path, int, int);
void ShowButtonStateAndPlaySound(ShipScreen *, ShipSprite *, int set, int animation, int sound);
int GetShipLogoAnimation(ShipScreen *);
u16 GetShipLogoPalette(ShipScreen *);
void SetUpCase(ShipCase *, int target, int, int kind);
void SetEntryPointFromTableB(ShipCase *);
void LoadCaseCharacters(ShipCase *);
void SetCaseTitleSprite(ShipCase *, ShipSprite *);
void SetCaseAuthorSprite(ShipCase *, ShipSprite *);
void SetCaseTitleMark(ShipCase *, ShipSprite *);
void SetCaseBrandSprite(ShipCase *, ShipSprite *);
void SetCaseOriginSprite(ShipCase *, ShipSprite *);
void SetPackageNumberCharacter(ShipCase *, int index, ShipSprite *);
void SetCaseDateSprite(ShipCase *, int index, ShipSprite *);
void SetCaseLengthDigits(ShipCase *, ShipSprite *, ShipSprite *, ShipSprite *);
void DrawCreationCase(ShipCase *, int kind, void *creation, int, int);
void ShowCasePreview(ShipCase *, void *creation);
void InitCanvasSurface(CanvasSurface *, int width, int height);
void SetSlideInFromLeft(ShipSprite *, int distance);
void SetSlideInFromRight(ShipSprite *, int distance);
void SetSpriteAnimParams(void *sprite, int cells, int animations, int);
void LoadScreenSoundGroup(void *sound, int group);
void PlayMusicOnce(void *sound, int music);
void LoadKeyboard(Keyboard *, int, int, int, int);
int ResumeTutorialScript(ShipScriptPanel *);
void SetUpSceneBalloon(ShipScreen *);
void SetUpEventProcSprite(ShipScriptPanel *, int cells, int animations, int, int);
void StartShipZoom(ShipScreen *, int zoom, int target);

extern u8 str_Menu_Ship[], str_ShipB0_NCLR[], str_ShipO0_NCLR[], str_ShipO1_NCGR_P[],
    str_ShipO0_NCGR_P[], str_Ship0_NCER[], str_Ship0_NANR[], str_Ship1_NCER[], str_Ship1_NANR[],
    str_Menu_Misc_ov016[], str_MBaseBWindow0_NCGR_ov016[], str_MBaseWindow2_NSCR_ov016[];
/* The layout tables of the scene's lists. */
extern u8 SetUpShipScreen_data_021e43f0[], SetUpShipScreen_data_021e49f0[], target_021e58d0[],
    SetUpShipScreen_data_021e47b0[], target_021e5e88[], target_021e5c48[], target_021e5990[],
    SetUpShipScreen_data_021e4570[], SetUpShipScreen_data_021e4270[], SetUpShipScreen_data_021e42b0[],
    SetUpShipScreen_data_021e4230[], SetUpShipScreen_data_021e42f0[], SetUpShipScreen_data_021e4370[];
/* gShipFiles: the names of the scene's files (enum ShipFile);
 * SetUpShipScreen_data_021e41c0: the tilemaps by enum ShipTilemap;
 * SetUpShipScreen_data_021e41a6: the logos' width and height by kind. */
extern u8 *gShipFiles[], *SetUpShipScreen_data_021e41c0[];
extern u16 SetUpShipScreen_data_021e41a6[][2];
extern u8 gMessageBank[], gShipShowIntro;
extern int gShipPlaced, gShipKind, gEditLock;
extern SceneCallback gShipCallbacks[];
}

/* A word of a screen's settings that wwdiy/scene.h does not name; `screens`
 * is the local pointer to gScreens. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&screens[screen] + (offset)))

static inline void SetPalette(ShipSprite *sprite, u16 palette) {
  ((SpriteAttributes *)&sprite->attributes)->palette = palette;
}

static inline void SetTouchSize(ShipSprite *sprite, int width, int height) {
  sprite->touchWidth = width;
  sprite->touchHeight = height;
}

/* Entries of gShipFiles; the first six words are other data. */
enum ShipFile {
  SHIP_FILE_SHIPB0 = 6,       /* ShipB0.NCGR.P */
  SHIP_FILE_SHIPB1 = 7,       /* ShipB1.NCGR.P */
  SHIP_FILE_AFFINE = 8,       /* ShipBAffine.NCGR.P */
  SHIP_FILE_TILEMAP_PRE = 20, /* ShipTCPre.NSCR */
  SHIP_FILE_TILEMAP_FRAME = 21, /* ShipTCFrame.NSCR */
  SHIP_FILE_TILEMAP_TCB0 = 22 /* ShipTCB0.NSCR */
};

/* Loads the ship screen's graphics and places its sprites. With gShipPlaced 0
 * it prepares the pages where the package is chosen (preview, case, choice
 * rows, keyboard), with 1 the shipping animation (package, conveyor, truck,
 * "saved" message). */
extern "C" void SetUpShipScreen(ShipScreen *ship) {
  ReleaseShipScreenResources(ship);
  InitializeScenePromptControls(ship);
  LoadMessageBank(gMessageBank, SHIP_BANK_TEXT);
  LoadMessageBank(gMessageBank, SHIP_BANK_LOCK);
  ScreenSettings *screens = gScreens;
  ResetScreenSettings(screens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 1;
  screens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 0;
  screens[SCREEN_SUB].bgPriority[2] = 1;
  SCREEN_WORD(SCREEN_SUB, 0x70) = 2;
  screens[SCREEN_SUB].bgPriority[0] = 3;
  switch (gShipPlaced) {
  case 0:
    screens[SCREEN_SUB].bg0ScreenSize = 0;
    SCREEN_WORD(SCREEN_SUB, 0x24) = 0;
    SCREEN_WORD(SCREEN_SUB, 0x34) = 0;
    SCREEN_WORD(SCREEN_SUB, 0x50) = 1;
    screens[SCREEN_SUB].bg0CharBase = 1;
    screens[SCREEN_SUB].bg1CharBase = 1;
    screens[SCREEN_SUB].bg2CharBase = 3;
    screens[SCREEN_SUB].bg3CharBase = 5;
    break;
  case 1:
    screens[SCREEN_SUB].bg0ScreenSize = 2;
    SCREEN_WORD(SCREEN_SUB, 0x24) = 0;
    SCREEN_WORD(SCREEN_SUB, 0x34) = 0;
    SCREEN_WORD(SCREEN_SUB, 0x50) = 1;
    screens[SCREEN_SUB].bg0CharBase = 1;
    screens[SCREEN_SUB].bg1CharBase = 1;
    screens[SCREEN_SUB].bg2CharBase = 5;
    screens[SCREEN_SUB].bg3CharBase = 5;
    break;
  }

  /* The centre of the zoom. */
  SCREEN_WORD(SCREEN_SUB, 0xa4) = 0x81;
  SCREEN_WORD(SCREEN_SUB, 0xa8) = 0x58;
  screens[SCREEN_SUB].windowEnable = 0;
  SCREEN_WORD(SCREEN_MAIN, 0x04) = 0;
  screens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  SCREEN_WORD(SCREEN_MAIN, 0x68) = 0;
  SCREEN_WORD(SCREEN_MAIN, 0x70) = 1;
  screens[SCREEN_MAIN].bgPriority[2] = 2;
  screens[SCREEN_MAIN].bgPriority[0] = 3;
  switch (gShipPlaced) {
  case 1:
    screens[SCREEN_MAIN].bg0ScreenSize = 2;
    SCREEN_WORD(SCREEN_MAIN, 0x24) = 0;
    SCREEN_WORD(SCREEN_MAIN, 0x34) = 0;
    SCREEN_WORD(SCREEN_MAIN, 0x4c) = 2;
    break;
  case 0:
    screens[SCREEN_MAIN].bg0ScreenSize = 0;
    SCREEN_WORD(SCREEN_MAIN, 0x24) = 0;
    SCREEN_WORD(SCREEN_MAIN, 0x34) = 0;
    SCREEN_WORD(SCREEN_MAIN, 0x4c) = 0;
    break;
  }
  screens[SCREEN_MAIN].bg0CharBase = 1;
  screens[SCREEN_MAIN].bg1CharBase = 1;
  screens[SCREEN_MAIN].bg2CharBase = 3;
  screens[SCREEN_MAIN].bg3CharBase = 5;
  screens[SCREEN_MAIN].windowEnable = 0;
  ApplyDisplaySettings(screens);
  SetRomDirectory(str_Menu_Ship);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG,
                           str_ShipB0_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                           str_ShipO0_NCLR, 0);
  {
    u8 *characters = gShipFiles[SHIP_FILE_SHIPB0];
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, characters, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, characters, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, characters, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, characters, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, characters, 0, 1);
  }
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_ShipO1_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_ShipO0_NCGR_P, 0, 1);
  InitCanvasSurface(&ship->helpImage, 0x18, 3);
  if (gShipPlaced == 0) {
    u8 *characters = gShipFiles[SHIP_FILE_SHIPB1];
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, characters, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, gShipFiles[SHIP_FILE_AFFINE], 0, 1);
    if (gShipShowIntro == 0)
      LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, characters, 0, 1);
  } else {
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, gShipFiles[SHIP_FILE_SHIPB1], 0, 1);
  }
  BgLayer *layers = gBgLayers;
  ResetBackgroundLayers(layers);
  if (gShipPlaced == 1)
    AllocateTilemapCells(&layers[4], 2);
  ClearAllBgLayers(layers);
  LoadScreenTilemap(&layers[4], gShipFiles[SHIP_FILE_TILEMAP_FRAME], 0, 0);
  LoadScreenTilemap(&layers[7], gShipFiles[SHIP_FILE_TILEMAP_PRE], 0, 0);
  LoadScreenTilemap(layers, gShipFiles[SHIP_FILE_TILEMAP_TCB0], 0, 0);
  layers[0].visible = 1;
  layers[1].visible = 1;
  layers[2].visible = 1;
  layers[3].visible = 1;
  layers[4].visible = 1;
  layers[6].visible = 1;
  layers[7].visible = 1;
  if (gShipPlaced == 1) {
    for (int i = 0; i < SHIP_TILEMAPS; i++)
      LoadScreenTilemap(&ship->tilemaps[i], SetUpShipScreen_data_021e41c0[i], 0, 0);
    CopyWholeTilemap(&layers[3], 0, &ship->tilemaps[SHIP_TILEMAP_TRUCK]);
  }
  ship->sprites[0].files[0] = (void *)LoadCellBankFile(&ship->sprites[0].cells, str_Ship0_NCER, 0);
  ship->sprites[0].files[1] =
      (void *)LoadAnimationBankFile(&ship->sprites[0].animations, str_Ship0_NANR, 0);
  ship->sprites[1].files[0] = (void *)LoadCellBankFile(&ship->sprites[1].cells, str_Ship1_NCER, 0);
  ship->sprites[1].files[1] =
      (void *)LoadAnimationBankFile(&ship->sprites[1].animations, str_Ship1_NANR, 0);
  SetRomDirectory(str_Menu_Misc_ov016);
  LoadCanvasCharFileWithFormat(&ship->windowImage, str_MBaseBWindow0_NCGR_ov016, 0, 0);
  LoadScreenTilemap(&ship->windowTilemap, str_MBaseWindow2_NSCR_ov016, 0, 0);

  switch (gShipPlaced) {
  case 0: {
    AttachSpriteWidgetToVector(&ship->previewList, ship->preview, SetUpShipScreen_data_021e43f0,
                               SHIP_PREVIEW_SPRITES, RECEIVER(ship), ship->sprites[0].cells,
                               ship->sprites[0].animations, 0);
    ship->previewList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->previewList, 0);
    SetPalette(&ship->preview[1], ship->color);
    SetPalette(&ship->preview[2], ship->color);
    SetPalette(&ship->preview[3], ship->color);
    ShowButtonStateAndPlaySound(ship, &ship->preview[0], gShipKind, 0, 0);
    ShowButtonStateAndPlaySound(ship, &ship->preview[1], gShipKind, 0, 0);
    ShowButtonStateAndPlaySound(ship, &ship->preview[2], gShipKind, 0, 0);
    ShowButtonStateAndPlaySound(ship, &ship->preview[3], gShipKind, ship->shape % 8, 0);
    ShowButtonStateAndPlaySound(ship, &ship->preview[4], gShipKind, GetShipLogoAnimation(ship), 0);
    SetUpCase(&ship->packageCase, GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 1, gShipKind);
    SetEntryPointFromTableB(&ship->packageCase);
    ship->packageCase.receiver = RECEIVER(ship);
    LoadCaseCharacters(&ship->packageCase);
    AttachSpriteWidgetToVector((ShipList *)&ship->packageCase, ship->caseSprites,
                               SetUpShipScreen_data_021e49f0, SHIP_CASE_SPRITES, RECEIVER(ship),
                               ship->sprites[0].cells, ship->sprites[0].animations, 0);
    SetCaseTitleSprite(&ship->packageCase, &ship->caseSprites[0]);
    SetCaseAuthorSprite(&ship->packageCase, &ship->caseSprites[1]);
    SetCaseTitleMark(&ship->packageCase, &ship->caseSprites[2]);
    SetCaseBrandSprite(&ship->packageCase, &ship->caseSprites[4]);
    SetCaseOriginSprite(&ship->packageCase, &ship->caseSprites[3]);
    for (int i = 8; i <= 22; i++)
      SetPackageNumberCharacter(&ship->packageCase, i - 8, &ship->caseSprites[i]);
    for (int i = 23; i <= 28; i++)
      SetCaseDateSprite(&ship->packageCase, i - 23, &ship->caseSprites[i]);
    SetCaseLengthDigits(&ship->packageCase, &ship->caseSprites[5], &ship->caseSprites[6],
                        &ship->caseSprites[7]);
    ship->packageCase.unknown38 = 0x100;
    DrawCreationCase(&ship->packageCase, gShipKind, gSaveManager.writeRecord, -1, 1);
    if (gShipKind == SHIP_KIND_GAME)
      ShowCasePreview(&ship->packageCase, gSaveManager.writeRecord);
    AttachSpriteWidgetToVector(&ship->navList, ship->navButtons, target_021e58d0, SHIP_NAV_BUTTONS,
                               RECEIVER(ship), ship->sprites[1].cells, ship->sprites[1].animations, 0);
    ship->navList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->navList, 0);

    /* A lesson can not be left. */
    SetControlVisibility(&ship->navButtons[SHIP_NAV_QUIT], gEditLock != SHIP_EDIT_LESSON);
    SetSlideInFromLeft(&ship->navButtons[SHIP_NAV_QUIT], 0x30);
    SetSlideInFromLeft(&ship->navButtons[SHIP_NAV_BACK], 0x30);
    SetSlideInFromRight(&ship->navButtons[SHIP_NAV_NEXT], 0x30);
    AttachSpriteWidgetToVector(&ship->colorList, ship->colors, SetUpShipScreen_data_021e47b0,
                               SHIP_COLOR_SPRITES, RECEIVER(ship), ship->sprites[1].cells,
                               ship->sprites[1].animations, 0);
    ship->colorList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->colorList, 0);
    AttachSpriteWidgetToVector(&ship->shapeList, ship->shapes, target_021e5e88, SHIP_SHAPE_SPRITES,
                               RECEIVER(ship), ship->sprites[1].cells, ship->sprites[1].animations, 0);
    ship->shapeList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->shapeList, 0);
    AttachSpriteWidgetToVector(&ship->logoList, ship->logos, target_021e5c48, SHIP_LOGO_SPRITES,
                               RECEIVER(ship), ship->sprites[1].cells, ship->sprites[1].animations, 0);
    ship->logoList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->logoList, 0);
    for (int i = 0; i < SHIP_LOGO_STYLES; i++) {
      SetTouchSize(&ship->logos[i], SetUpShipScreen_data_021e41a6[gShipKind][0],
                   SetUpShipScreen_data_021e41a6[gShipKind][1]);
    }
    ShowButtonStateAndPlaySound(ship, &ship->logos[SHIP_LOGO_CURSOR], gShipKind, 0, 0);
    AttachSpriteWidgetToVector(&ship->lockList, ship->locks, target_021e5990, SHIP_LOCK_SPRITES,
                               RECEIVER(ship), ship->sprites[1].cells, ship->sprites[1].animations, 0);
    ship->lockList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->lockList, 0);
    SetEntryAnimation(&ship->locks[SHIP_LOCK_FREE], gShipKind, 0);
    SetEntryAnimation(&ship->locks[SHIP_LOCK_LOCKED], gShipKind, 0);
    SetControlVisibility(ship->base.widgets, 0);
    AddDisplayChild(&ship->base.control, &ship->colorList);
    AddDisplayChild(&ship->base.control, &ship->shapeList);
    AddDisplayChild(&ship->base.control, &ship->logoList);
    AddDisplayChild(&ship->base.control, &ship->lockList);
    AddDisplayChild(&ship->base.control, &ship->navList);
    AddDisplayChild(&ship->base.control, &ship->previewList);
    AddDisplayChild(&ship->base.control, &ship->packageCase);
    AddDisplayChild(&ship->base.control, ship->base.widgets);
    AddDisplayChild(&ship->base.control, &ship->keyboard);
    ship->keyboard.list.receiver = RECEIVER(ship);
    LoadKeyboard(&ship->keyboard, 0x370, 0x24, 0x27, 0x2d);

    /* The description may stay blank. */
    ship->keyboard.allowBlank = 1;
    SetSpriteAnimationIndex(ship->keyboard.cancelButton.image, ship->keyboard.cancelAnimation = 4);
    SetControlVisibility(&ship->keyboard, 0);
    break;
  }
  case 1: {
    AttachSpriteWidgetToVector(&ship->finaleList, ship->finale, SetUpShipScreen_data_021e4570,
                               SHIP_FINALE_SPRITES, RECEIVER(ship), ship->sprites[0].cells,
                               ship->sprites[0].animations, 0);
    ship->finaleList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->finaleList, 0);
    SetPalette(&ship->finale[1], ship->color);
    SetPalette(&ship->finale[7], ship->color);
    SetPalette(&ship->finale[2], GetShipLogoPalette(ship));
    SetPalette(&ship->finale[8], GetShipLogoPalette(ship));
    ShowButtonStateAndPlaySound(ship, &ship->finale[1], gShipKind, ship->shape % 8, 0);
    ShowButtonStateAndPlaySound(ship, &ship->finale[7], gShipKind, ship->shape % 8, 0);
    ShowButtonStateAndPlaySound(ship, &ship->finale[2], gShipKind, GetShipLogoAnimation(ship), 0);
    ShowButtonStateAndPlaySound(ship, &ship->finale[8], gShipKind, GetShipLogoAnimation(ship), 0);
    ship->conveyorList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->conveyorList, 0);

    for (int i = 0; i < SHIP_CONVEYOR_PAIRS; i++) {
      /* The box, and the logo on it, start above the screen. */
      int pair = i * 2;
      SetSpriteAnimParams(&ship->conveyor[pair], ship->sprites[1].cells, ship->sprites[1].animations, 0);

      ((SpriteVirtuals *)&ship->conveyor[pair])->attach(SetUpShipScreen_data_021e4270, RECEIVER(ship));
      ship->conveyor[pair].y -= 192;
      SetPalette(&ship->conveyor[pair], ship->color);
      ShowButtonStateAndPlaySound(ship, &ship->conveyor[pair], gShipKind, ship->shape % 8, 0);
      AddDisplayChild(&ship->conveyorList, &ship->conveyor[pair]);
      ShipSprite *logo = &ship->conveyor[pair + 1];
      SetSpriteAnimParams(logo, ship->sprites[1].cells, ship->sprites[1].animations, 0);
      ((SpriteVirtuals *)logo)->attach(SetUpShipScreen_data_021e42b0, RECEIVER(ship));
      ship->conveyor[pair + 1].y -= 192;
      SetPalette(logo, GetShipLogoPalette(ship));
      ShowButtonStateAndPlaySound(ship, logo, gShipKind, GetShipLogoAnimation(ship), 0);
      AddDisplayChild(&ship->conveyorList, logo);
    }
    AttachSpriteWidgetToVector(&ship->list8A58, ship->sprite8B30, SetUpShipScreen_data_021e4230, 1,
                               RECEIVER(ship), ship->sprites[1].cells, ship->sprites[1].animations, 0);
    ship->list8A58.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->list8A58, 0);
    AttachSpriteWidgetToVector(&ship->truckList, ship->truck, SetUpShipScreen_data_021e42f0,
                               SHIP_TRUCK_SPRITES, RECEIVER(ship), ship->sprites[1].cells,
                               ship->sprites[1].animations, 0);
    ship->truckList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->truckList, 0);
    AttachSpriteWidgetToVector(&ship->savedList, ship->saved, SetUpShipScreen_data_021e4370,
                               SHIP_SAVED_SPRITES, RECEIVER(ship), ship->sprites[1].cells,
                               ship->sprites[1].animations, 0);
    ship->savedList.receiver = RECEIVER(ship);
    SetControlVisibility(&ship->savedList, 0);
    AddDisplayChild(&ship->base.control, &ship->finaleList);
    AddDisplayChild(&ship->base.control, &ship->conveyorList);
    AddDisplayChild(&ship->base.control, &ship->list8A58);
    AddDisplayChild(&ship->base.control, &ship->truckList);
    AddDisplayChild(&ship->base.control, &ship->savedList);
    break;
  }
  }

  AddDisplayChild(&ship->base.control, &ship->timer);
  AddDisplayChild(&ship->base.control, &ship->savingWindow);
  AddDisplayChild(&ship->base.control, &ship->base.promptList);
  AddDisplayChild(&ship->base.control, &ship->fade);
  AddDisplayChild(&ship->base.control, &ship->scriptPanel);
  ship->timer.receiver = RECEIVER(ship);
  SetSpriteAnimParams(&ship->savingWindow, ship->sprites[1].cells, ship->sprites[1].animations, 0);
  ship->savingWindow.sprite.x = 128;
  ship->savingWindow.sprite.y = 116;
  ship->savingWindow.sprite.receiver = RECEIVER(ship);
  *(ControlStep *)&ship->savingWindow.sprite.done = SHIP_STEP(SHIP_CB_SAVED_SETUP);
  SetControlVisibility(&ship->savingWindow, 0);
  ship->fade.receiver = RECEIVER(ship);
  ship->fade.flag21 = 1;
  if (ResumeTutorialScript(&ship->scriptPanel)) {
    SetUpSceneBalloon(ship);
    SetUpEventProcSprite(&ship->scriptPanel, ship->sprites[1].cells, ship->sprites[1].animations, 0, 0);
    ship->scriptPanel.receiver = RECEIVER(ship);
    ship->scriptPanel.fade = &ship->fade;
    ship->scriptPanel.panel = ship->base.panel;
    ship->scriptPanel.promptList = &ship->base.promptList;
  }
  StartShipZoom(ship, SHIP_ZOOM_NORMAL, SHIP_ZOOM_NORMAL);
  LoadScreenSoundGroup(&gSound, 20);
  PlayMusicOnce(&gSound, 368);
}
