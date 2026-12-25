#include "wwdiy/play_stage.h"
#include "wwdiy/scene.h"
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save_access.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct MakerScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (MakerScene::*MakerStep)();
#define RECEIVER(maker) static_cast<SceneControlBase *>((MakerScene *)(maker))
/* An entry of gMakerCallbacks (enum MakerCallback) for the scene's control. */
#define MAKER_STEP(index) static_cast<ControlStep>(((MakerStep *)gMakerCallbacks)[index])
#define NO_STEP (*(ControlStep *)&gNoCallback)

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
  u16 character : 10, priority : 2, palette : 4;
};

/* The first virtual functions of the sprites. */
struct SpriteVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void onEvent(int event);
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

/* The scene's own: FadeOutScreen slides fadeList out, StartSceneExitAnimation
 * moves the scene's control away. */
struct SceneVirtuals {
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
  virtual void fadeOut();
  virtual void slot15();
  virtual void startExitAnimation();
};

extern "C" {
void ReleaseMakerResources(MicrogameMaker *);
void InitializeScenePromptControls(MicrogameMaker *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void ClearVramTile(int target, int tile);
void AttachSpriteWidgetToVector(MakerList *, MakerWidget *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
int AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void SetEntryAnimation(MakerWidget *, int animation, int frame);
void *GetMessageString(void *bank, int message);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int);
void InitCanvasSurface(CanvasSurface *, int width, int height);
void LoadCanvasCharFileWithFormat(CanvasSurface *, void *path, int, int);
void AddRadioButtonArray(MakerButtonGroup *, MakerButton *, void *layout, int count, void *receiver, int cells,
                         int animations, int);
void SetRadioChangeHandler(MakerButtonGroup *, void *receiver, ControlStep);
void SelectRadioButton(MakerButtonGroup *, short index);
void SetSlideOutRight(MakerWidget *, int distance);
void SetSlideOutLeft(MakerWidget *, int distance);
void SetSlideInFromRight(MakerWidget *, int distance);
void SetSlideInFromLeft(MakerWidget *, int distance);
void MoveLeftThen(void *control, int distance, int frames, void *receiver, ControlStep done);
void MoveDisplayObjectSidewaysThen(void *control, int distance, int frames, void *receiver, ControlStep done);
void PlayMotionWithCallback(void *control, int, ControlStep done);
void JumpObjectMotionToForwardEnd(void *control);
void JumpObjectMotionToEnd(void *control);
void JumpMotionToEnd(void *motion);
void SetMotionReverse(void *control, int);
void SetSpriteAnimParams(void *sprite, int cells, int animations, int);
void PlaceDisplayObjectAt(void *control, void *at);
int ResumeTutorialScript(MakerScriptPanel *);
void SetUpSceneBalloon(MicrogameMaker *);
void HideMask(MakerSceneText *);
void SetUpEventProcSprite(MakerScriptPanel *, int cells, int animations, int, int);
void StartSceneHelpText(MicrogameMaker *, void *text);
void HideHelpTextLayer(MicrogameMaker *);
void InitTempoTiming(MakerTiming *, int);
int GetSpriteTileNumber(void *image);
void CopyVramToCanvas(CanvasSurface *, int target, int offset);
void DrawWorkCreationTitle(MakerWidget *);
void DrawGameStartPictures(MicrogameMaker *);
void DrawMakerObjectIcons(MicrogameMaker *);
int GetFreeObjectTileCount(void *game);
void ShowArtCapacityDigits(MicrogameMaker *, int points);
void RefreshMakerArtButtons(MicrogameMaker *);
void LayoutMakerAnimationPreviews(MicrogameMaker *, int object, int);
void DrawSongOverviewNotes(MicrogameMaker *);
void UpdateSongOverviewMarks(MicrogameMaker *);
void ShowMakerItemIcon(MicrogameMaker *);
void RefreshCreationModeScreen(MicrogameMaker *);
void ApplyMakerReadOnly(MicrogameMaker *);
void FreeHeapLocked(void *);
void *LoadFile(void *path, int);
void NNS_G2dFontInitAuto(void *font, void *file);
void *GetGameCommand(void *game);
void DrawRemappedSpriteText(MakerWidget *, void *font, void *text, int, int, int);
void LoadScreenSoundGroup(void *sound, int group);
int IsSaveFlag2ClearOrEditLocked();
void PlayMusicOnce(void *sound, int music);

extern u8 str_Menu_GTH[], str_GTHB_NCLR[], str_GTHO_NCLR[], str_GTHB_NCGR_P[], str_GTHO_NCGR_P[],
    str_GTHCanvas_NSCR[], str_GTHCanvas1_NSCR[], str_GTHBack0_NSCR[], str_GTHBack3_NSCR[],
    str_GTHBack1_NSCR[], str_GTHBack2_NSCR[], str_GTH_NCER_P[], str_GTH_NANR_P[], str_Menu_Misc_ov012[],
    str_MBaseBWindow0_NCGR_ov012[], str_MBaseOCanvasBg_NCGR_P_ov012[], str_MBaseWindow0_NSCR_ov012[],
    str_MBaseWindow1_NSCR_ov012[], str_MBaseWindow2_NSCR_ov012[], str_MBasePoint0_NSCR_ov012[],
    str_MBasePoint1_NSCR_ov012[], str_Common_ov012[], str_OrderFont16_NFTR_ov012[];
/* The layout tables of the scene's lists. */
extern u8 SetUpMicrogameMaker_data_021ea2d8[], target_021ed7d0[], target_021ed250[], target_021ed2d0[],
    target_021ed8d0[], target_021ed350[], target_021edcd0[], target_021ee190[],
    SetUpMicrogameMaker_data_021ea218[], SetUpMicrogameMaker_data_021ea3d8[], target_021ee910[],
    SetUpMicrogameMaker_data_021ea258[], SetUpMicrogameMaker_data_021ea4d8[],
    SetUpMicrogameMaker_data_021ea5d8[], target_021edb50[], SetUpMicrogameMaker_data_021eb8d8[],
    SetUpMicrogameMaker_data_021ea918[], SetUpMicrogameMaker_data_021ea6d8[], target_021ed458[],
    target_021ed518[], target_021ed9d0[], SetUpMicrogameMaker_data_021eab58[],
    SetUpMicrogameMaker_data_021eb018[], SetUpMicrogameMaker_data_021ea1d8[];
/* The names of the four tabs' tilemaps. */
extern u8 *SetUpMicrogameMaker_data_021ed170[];
extern u8 gMessageBank[], gMakerImporting;
extern int gEditLock, gMakerTab, gMakerArtItem;
/* With its size: without it the compiler loads an entry's words in the other
 * order. */
extern SceneCallback gMakerCallbacks[MAKER_CALLBACKS];
extern SceneCallback gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))

static inline void SetPriority(MakerWidget *sprite, int priority) {
  ((SpriteAttributes *)&sprite->attributes)->priority = priority;
}

/* Loads the hub's graphics and message banks and sets all its lists up: the
 * tabs, the buttons above them, the pickers of an import, the art, music,
 * assembly and info tabs, the length picker, and the scene script's sprite and
 * panel when a script runs. Then draws the game's title, pictures, icons and
 * song overview and shows the tab the hub was left on. */
extern "C" void SetUpMicrogameMaker(MicrogameMaker *maker) {
  ReleaseMakerResources(maker);
  InitializeScenePromptControls(maker);
  LoadMessageBank(gMessageBank, 10);
  LoadMessageBank(gMessageBank, 11);

  switch (maker->tabGroup.selected) {
  case MAKER_TAB_ART:
  case MAKER_TAB_ASSEMBLY:
    SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
    gScreens[SCREEN_SUB].bg3CharBase = 5;
    break;
  case MAKER_TAB_MUSIC:
    SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
    gScreens[SCREEN_SUB].bg3CharBase = 1;
    break;
  }
  SCREEN_WORD(SCREEN_SUB, 0x24) = 1;
  gScreens[SCREEN_SUB].bg1CharBase = 4;
  gScreens[SCREEN_SUB].bgPriority[0] = 2;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
  gScreens[SCREEN_SUB].bgPriority[2] = 3;
  if (gEditLock == MAKER_EDIT_READ_ONLY) {
    gScreens[SCREEN_SUB].layers &= ~2;
  }
  ApplyDisplaySettings(gScreens);
  SetRomDirectory(str_Menu_GTH);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG,
                           str_GTHB_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                           str_GTHO_NCLR, 0);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_GTHB_NCGR_P, 0,
                            1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE, str_GTHO_NCGR_P, 0, 1);
  InitCanvasSurface(&maker->commandImage, 0x20, 4);
  ResetBackgroundLayers(gBgLayers);
  SetTilemapFormatAndSize(&gSubBg1, 3, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[3].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  FillTilemapRange(&gMainBg1, 0);
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&gMainBg3, 0);
  FillTilemapRange(&gSubBg0, 0);
  FillTilemapRange(&gSubBg1, 0);
  FillTilemapRange(&gSubBg2, 0);

  LoadScreenTilemap(&maker->frameTiles, str_GTHCanvas_NSCR, 0, 0);
  LoadScreenTilemap(&maker->panelTilemap, str_GTHCanvas1_NSCR, 0, 0);
  LoadScreenTilemap(&maker->tilemap2758, str_GTHBack0_NSCR, 0, 0);
  LoadScreenTilemap(&maker->tilemap276C, str_GTHBack3_NSCR, 0, 0);
  for (int i = 0; i < MAKER_TABS; i++) {
    LoadScreenTilemap(&maker->tabTilemaps[i], SetUpMicrogameMaker_data_021ed170[i], 0, 0);
  }
  LoadScreenTilemap(&maker->blinkTilemaps[0], str_GTHBack1_NSCR, 0, 0);
  LoadScreenTilemap(&maker->blinkTilemaps[1], str_GTHBack2_NSCR, 0, 0);
  maker->paletteFile = (void *)LoadCellBankFile(&maker->spritePalette, str_GTH_NCER_P, 1);
  maker->textureFile = (void *)LoadAnimationBankFile(&maker->spriteCharacters, str_GTH_NANR_P, 1);
  SetRomDirectory(str_Menu_Misc_ov012);
  LoadCanvasCharFileWithFormat(&maker->promptImage, str_MBaseBWindow0_NCGR_ov012, 0, 0);
  LoadCanvasCharFileWithFormat(&maker->image2640, str_MBaseOCanvasBg_NCGR_P_ov012, 0, 1);
  LoadScreenTilemap(&maker->tilemap27D0, str_MBaseWindow0_NSCR_ov012, 0, 0);
  LoadScreenTilemap(&maker->promptTiles, str_MBaseWindow1_NSCR_ov012, 0, 0);
  LoadScreenTilemap(&maker->errorPromptTiles, str_MBaseWindow2_NSCR_ov012, 0, 0);
  LoadScreenTilemap(&maker->spendTiles, str_MBasePoint0_NSCR_ov012, 0, 0);
  LoadScreenTilemap(&maker->refundTiles, str_MBasePoint1_NSCR_ov012, 0, 0);

  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);

  AddRadioButtonArray(&maker->tabGroup, maker->tabButtons, SetUpMicrogameMaker_data_021ea2d8, MAKER_TABS,
                      RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->gameButtonList, maker->gameButtons, target_021ed7d0, 4,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->newPartPanel, maker->newPartButtons, target_021ed250, 2,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->partPanel, maker->partButtons, target_021ed2d0, 2, RECEIVER(maker),
                             maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->objectPanel, maker->objectButtons, target_021ed8d0, 4, RECEIVER(maker),
                             maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->copyPanel, maker->copyPanelWidgets, target_021ed350, 2,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->importList, maker->importWidgets, target_021edcd0, 19, RECEIVER(maker),
                             maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->importAnimationList, maker->importAnimationWidgets, target_021ee190,
                             30, RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->iconList, &maker->icon, SetUpMicrogameMaker_data_021ea218, 1,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->fadeList, maker->fadeWidgets, SetUpMicrogameMaker_data_021ea3d8, 4,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->artList, maker->artButtons, target_021ee910, ART_BUTTONS,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->objectNameList, maker->objectNameWidgets,
                             SetUpMicrogameMaker_data_021ea258, 2, RECEIVER(maker), maker->spritePalette,
                             maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->costList, maker->costDigits, SetUpMicrogameMaker_data_021ea4d8, 4,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->capacityList, maker->capacityDigits, SetUpMicrogameMaker_data_021ea5d8,
                             4, RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->musicList, maker->musicButtons, target_021edb50, 6, RECEIVER(maker),
                             maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->songList, maker->songWidgets, SetUpMicrogameMaker_data_021eb8d8, 50,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->barList, maker->barMarks, SetUpMicrogameMaker_data_021ea918, 9,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->secondBarList, maker->secondBarMarks,
                             SetUpMicrogameMaker_data_021ea6d8, 9, RECEIVER(maker), maker->spritePalette,
                             maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->assemblyList, maker->assemblyItems, target_021ed458, 3,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->infoList, maker->infoWidgets, target_021ed518, 3, RECEIVER(maker),
                             maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->lengthPicker, maker->lengthWidgets, target_021ed9d0, 6,
                             RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->shortPreviewList, maker->shortPreview,
                             SetUpMicrogameMaker_data_021eab58, 19, RECEIVER(maker), maker->spritePalette,
                             maker->spriteCharacters, 0);
  AttachSpriteWidgetToVector(&maker->longPreviewList, maker->longPreview, SetUpMicrogameMaker_data_021eb018,
                             35, RECEIVER(maker), maker->spritePalette, maker->spriteCharacters, 0);

  SetRadioChangeHandler(&maker->tabGroup, RECEIVER(maker), MAKER_STEP(MAKER_CB_SELECT_TAB));
  SetSlideOutRight(&maker->importWidgets[IMPORT_BUTTON_OK], 48);
  SetSlideOutLeft(&maker->importWidgets[IMPORT_BUTTON_BACK], 48);
  SetSlideOutRight(&maker->importAnimationWidgets[IMPORT_ANIMATION_OK], 48);
  SetSlideOutLeft(&maker->importAnimationWidgets[IMPORT_ANIMATION_BACK], 48);

  /* The game's slot number and the edit lock; not during an import. */
  int slot = gSaveManager.pairSlot[0];
  if (gEditLock != MAKER_EDIT_FREE) slot = 2;
  SetEntryAnimation(&maker->fadeWidgets[2], 0, slot);
  SetControlVisibility(&maker->fadeWidgets[2], !gMakerImporting);
  SetControlVisibility(&maker->fadeWidgets[2], !gMakerImporting);
  SetControlVisibility(&maker->fadeWidgets[3], !gMakerImporting);
  SetEntryAnimation(&maker->fadeWidgets[3], 0, gEditLock);

  MoveLeftThen(&maker->icon, 72, 8, RECEIVER(maker), MAKER_STEP(MAKER_CB_ICON_MOVED));
  SetControlVisibility(&maker->importAnimationList, 0);
  MoveDisplayObjectSidewaysThen(&maker->objectNameList, 72, 8, RECEIVER(maker),
                                MAKER_STEP(MAKER_CB_OBJECT_NAME_MOVED));
  JumpObjectMotionToForwardEnd(&maker->objectNameList);
  SetMotionReverse(&maker->objectNameList, 0);
  MoveDisplayObjectSidewaysThen(&maker->costList, 72, 8, RECEIVER(maker), MAKER_STEP(MAKER_CB_COST_MOVED));
  JumpObjectMotionToForwardEnd(&maker->costList);
  SetMotionReverse(&maker->costList, 0);
  if (gMakerTab != MAKER_TAB_ART) {
    JumpObjectMotionToEnd(&maker->objectNameList);
    JumpObjectMotionToEnd(&maker->costList);
  }
  MoveDisplayObjectSidewaysThen(&maker->capacityList, 72, 8, 0, NO_STEP);
  if (gMakerArtItem == MAKER_ART_BACKGROUND) {
    JumpMotionToEnd(maker->capacityList.motion);
  }
  maker->artList.receiver = RECEIVER(maker);

  for (int i = 0; i < MAKER_ANIMATIONS; i++) {
    MakerWidget *preview = &maker->animationPreviews[i];
    SetSpriteAnimParams(preview, maker->spritePalette, maker->spriteCharacters, 0);
    SetSpriteAnimationIndex(preview->image, (short)(i + 137));
    maker->animationPreviews[i].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    maker->animationPreviews[i].x = 5;

    MakerWidget *box = &maker->widgetsE784[i];
    SetSpriteAnimParams(box, maker->spritePalette, maker->spriteCharacters, 0);
    SetSpriteAnimationIndex(box->image, 141);
    maker->widgetsE784[i].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;

    MakerWidget *label = &maker->widgetsE1C4[i];
    SetSpriteAnimParams(&maker->widgetsE1C4[i], maker->spritePalette, maker->spriteCharacters, 0);
    SetSpriteAnimationIndex(label->image, 145);
    maker->widgetsE1C4[i].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    maker->widgetsE1C4[i].x = 5;

    for (int j = 0; j < MAKER_FRAMES; j++) {
      SetSpriteAnimParams(&maker->frameMarks[i][j], maker->spritePalette, maker->spriteCharacters, 0);
      MakerWidget *mark = &maker->frameMarks[i][j];
      SetSpriteAnimationIndex(mark->image, (short)(j + FRAME_MARK_USED));
      maker->frameMarks[i][j].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
      AddDisplayChild(&maker->animationRows[i], mark);
    }
    AddDisplayChild(&maker->animationRows[i], label);
    AddDisplayChild(&maker->animationRows[i], box);
    AddDisplayChild(&maker->animationRows[i], preview);
    for (int j = 0; j < MAKER_ANIMATIONS; j++)
      AddDisplayChild(&maker->animationRows[j], &maker->widgetsE1C4[j]);
    AddDisplayChild(&maker->animationPanel, &maker->animationRows[i]);
    SetControlVisibility(&maker->animationPanel, 0);
  }

  SetSpriteAnimParams(&maker->commandSprite, maker->spritePalette, maker->spriteCharacters, 0);
  SetSpriteAnimationIndex(maker->commandSprite.image, 185);
  maker->commandSprite.x = 128;
  maker->commandSprite.y = 96;
  maker->commandSprite.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;

  /* The length picker. */
  maker->lengthChoice = ((u8 *)gSaveManager.writeRecord)[MAKER_GAME_LENGTH];
  maker->lengthWidgets[MAKER_LENGTH_SHORT].motionX = 0;
  maker->lengthWidgets[MAKER_LENGTH_LONG].motionX = 0;
  SetControlVisibility(&maker->lengthWidgets[2], 0);
  PlaceDisplayObjectAt(&maker->lengthWidgets[LENGTH_CURSOR], &maker->lengthWidgets[maker->lengthChoice]);
  SetSlideInFromRight(&maker->lengthWidgets[LENGTH_BUTTON_OK], 48);
  SetSlideInFromLeft(&maker->lengthWidgets[LENGTH_BUTTON_CANCEL], 48);
  SetEntryAnimation(&maker->infoWidgets[INFO_LENGTH], 0, maker->lengthChoice);
  SetPriority(&maker->shortPreview[17], 3);
  SetPriority(&maker->longPreview[33], 3);
  SetSpriteAnimParams(&maker->promptSprite, maker->spritePalette, maker->spriteCharacters, 0);
  maker->promptSprite.sprite.x = 128;
  maker->promptSprite.sprite.y = 108;
  maker->promptSprite.sprite.receiver = RECEIVER(maker);
  SetControlVisibility(&maker->promptSprite, 0);
  maker->fade.receiver = RECEIVER(maker);
  maker->fade.flag21 = 1;

  AddDisplayChild(&maker->artPanel, &maker->artList);
  AddDisplayChild(&maker->artPanel, &maker->animationPanel);
  AddDisplayChild(&maker->artPanel, &maker->objectNameList);
  AddDisplayChild(&maker->artPanel, &maker->costList);
  AddDisplayChild(&maker->artPanel, &maker->capacityList);
  AddDisplayChild(&maker->musicPanel, &maker->musicList);
  AddDisplayChild(&maker->musicPanel, &maker->songList);
  AddDisplayChild(&maker->musicPanel, &maker->barList);
  AddDisplayChild(&maker->musicPanel, &maker->secondBarList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->tabGroup);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->gameButtonList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->newPartPanel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->partPanel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->objectPanel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->copyPanel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->importList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->importAnimationList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->fadeList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->iconList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->artPanel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->musicPanel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->assemblyList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->commandSprite);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->infoList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->shortPreviewList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->longPreviewList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->lengthPicker);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->promptSprite);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->base.widgets[0]);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->textEditor);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->base.promptList);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->scriptSprite);
  AddDisplayChild(MAKER_CONTROL(maker), maker->base.panel);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->sceneText);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->fade);
  AddDisplayChild(MAKER_CONTROL(maker), &maker->scriptPanel);

  if (ResumeTutorialScript(&maker->scriptPanel) != 0) {
    SetUpSceneBalloon(maker);
    HideMask(&maker->sceneText);
    maker->sceneText.receiver = RECEIVER(maker);
    SetSpriteAnimParams(&maker->scriptSprite, maker->spritePalette, maker->spriteCharacters, 0);
    ((SpriteVirtuals *)&maker->scriptSprite)->attach(SetUpMicrogameMaker_data_021ea1d8, RECEIVER(maker));
    SetControlVisibility(&maker->scriptSprite, 0);
    maker->scriptSprite.order = 1;
    SetUpEventProcSprite(&maker->scriptPanel, maker->spritePalette, maker->spriteCharacters, 0, 0x29);
    maker->scriptPanel.receiver = RECEIVER(maker);
    maker->scriptPanel.fade = &maker->fade;
    maker->scriptPanel.panel = maker->base.panel;
    maker->scriptPanel.sprite = &maker->scriptSprite;
    maker->scriptPanel.text = &maker->sceneText;
    maker->scriptPanel.promptList = &maker->base.promptList;
    maker->scriptPanel.promptFrame = &maker->promptTiles;
    maker->scriptPanel.unknownD8 = 0x260;
    *(ControlStep *)&maker->scriptPanel.leave = MAKER_STEP(MAKER_CB_SCRIPT_LEAVE);
  }

  StartSceneHelpText(maker, GetMessageString(gMessageBank, MAKER_MSG_HELP_TEXT + 5));
  maker->textEditor.list.receiver = RECEIVER(maker);
  SetControlVisibility(&maker->textEditor, 0);
  InitTempoTiming(&maker->songTiming, 0);
  maker->songPass = 0;
  InitCanvasSurface(&maker->overviewBlank1, 8, 8);
  InitCanvasSurface(&maker->overviewBlank2, 8, 8);
  CopyVramToCanvas(&maker->overviewBlank1, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ,
                   GetSpriteTileNumber(maker->musicButtons[MUSIC_BUTTON_EMPTY].image) * 128);
  CopyVramToCanvas(&maker->overviewBlank2, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ,
                   (GetSpriteTileNumber(maker->musicButtons[MUSIC_BUTTON_EMPTY].image) * 128) + 0x800);
  DrawWorkCreationTitle(&maker->fadeWidgets[1]);
  DrawGameStartPictures(maker);
  DrawMakerObjectIcons(maker);
  ShowArtCapacityDigits(maker, GetFreeObjectTileCount(gSaveManager.writeRecord));
  RefreshMakerArtButtons(maker);
  LayoutMakerAnimationPreviews(maker, gMakerArtItem - 1, 0);
  DrawSongOverviewNotes(maker);
  UpdateSongOverviewMarks(maker);
  ShowMakerItemIcon(maker);
  if (maker->fontFile != 0) {
    FreeHeapLocked(maker->fontFile);
    maker->fontFile = 0;
  }
  SetRomDirectory(str_Common_ov012);
  maker->fontFile = LoadFile(str_OrderFont16_NFTR_ov012, 0);
  NNS_G2dFontInitAuto(maker->font, maker->fontFile);
  DrawRemappedSpriteText(&maker->commandSprite, maker->font, GetGameCommand(gSaveManager.writeRecord), 0, 1,
                         1);
  SelectRadioButton(&maker->tabGroup, gMakerTab);
  RefreshCreationModeScreen(maker);
  ApplyMakerReadOnly(maker);

  /* Lets the tab chosen play its animation. */
  ((SpriteVirtuals *)&maker->tabButtons[gMakerTab])->onEvent(0x1e000);
  if (gEditLock == MAKER_EDIT_3) {
    /* Straight to the picture: no bars and no help. */
    ((SceneVirtuals *)maker)->startExitAnimation();
    HideHelpTextLayer(maker);
    PlayMotionWithCallback(&maker->icon, 0, NO_STEP);
    JumpObjectMotionToEnd(&maker->icon);
    ((SceneVirtuals *)maker)->fadeOut();
    JumpObjectMotionToEnd(&maker->fadeList);
  }
  if (gMakerImporting == 0) {
    LoadScreenSoundGroup(&gSound, 22);
    if (IsSaveFlag2ClearOrEditLocked() != 0) {
      PlayMusicOnce(&gSound, 353);
    }
  }
}
