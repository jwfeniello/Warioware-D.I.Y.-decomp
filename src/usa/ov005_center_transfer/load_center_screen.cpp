#include "wwdiy/center.h"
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
struct CenterReceiver : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (CenterReceiver::*ReceiverStep)();
#define RECEIVER(scene) static_cast<SceneControlBase *>((CenterReceiver *)(scene))
/* Stores an entry of gCenterSteps (enum CenterStep) for the scene's control. */
#define CENTER_CONTROL_STEP(index) static_cast<ControlStep>(((ReceiverStep *)gCenterSteps)[index])
#define SET_STEP(field, index) (*(ControlStep *)&(field) = CENTER_CONTROL_STEP(index))

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
  u16 character : 10, priority : 2, palette : 4;
};
/* Control flags at +0x20 (SCENE_CONTROL_LOCKED is the top bit). */
struct ControlFlags {
  u8 low : 4, bit4 : 1, touchable : 1, bit6 : 1, locked : 1;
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
  virtual void attach(const void *layout, void *receiver);
};
#define ATTACH(sprite, layout) ((SpriteVirtuals *)(sprite))->attach(layout, RECEIVER(scene))
#define LAYOUT(table, index) (&((MenuLayout *)(table))[index])
#define CHILD_COUNT(array) (sizeof(array) / sizeof((array)[0]))

/* std::string's edits take an empty tag object by value. */
struct Tag {};
/* The name of a sprite set and the engine it is for. */
struct SpriteSetPlace {
  const char *name;
  int target;
};
/* The picture of a carrier: from the store's set or from the main one. */
struct CarrierSprite {
  u8 store;
  u8 pad1;
  short animation;
};

extern "C" {
void FreeCenterScreen(CenterScene *);
void InitializeScenePromptControls(CenterScene *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void ClearVramTile(int target, int tile);
void AttachSpriteWidgetToVector(void *, MenuSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
int AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void SetEntryAnimation(MenuSprite *, int animation, int frame);
void MI_StopDma(int channel);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int);
void ClearThreeWords(void *);
void StringReserve(void *, int);
int GetStringLength(void *);
int strlen(const char *);
void StringReplaceRange(void *, int, int, const char *, const char *, Tag);
void *GetStringText(void *);
void StringDestruct(void *);
void FreeHeapLocked(void *);
void *ReadFileIntoBuffer(const void *path, void *data, int *length);
void FillTilemapSequence(BgLayer *, int x, int y, int tile, int width, int height);
void SetUpCase(CreationCase *, int target, int, int kind);
void LoadCaseCharacters(CreationCase *);
void LoadCasePalette(CreationCase *);
void SetCaseTitleSprite(CreationCase *, MenuSprite *);
void SetCaseAuthorSprite(CreationCase *, MenuSprite *);
void SetCaseTitleMark(CreationCase *, MenuSprite *);
void SetCaseBrandSprite(CreationCase *, MenuSprite *);
void SetCaseOriginSprite(CreationCase *, MenuSprite *);
void SetCaseLengthDigits(CreationCase *, MenuSprite *, MenuSprite *, MenuSprite *);
void SetPackageNumberCharacter(CreationCase *, int index, MenuSprite *);
void SetCaseDateSprite(CreationCase *, int index, MenuSprite *);
void SetCaseBackDigit(CreationCase *, int index, MenuSprite *);
void SetCaseChartMark(CreationCase *, MenuSprite *);
void ShowCase(CenterScene *, int show, int atOnce, int source);
void LoadCenterSprite(CenterScene *, int set, MenuSprite *, void *list);
void PlaceDisplayObject(void *control, short x, short y);
void MoveDisplayObjectTo(void *control, short x, short y, int frames, int curve);
void SetSlideInFromTop(void *, int distance);
void SetSlideInFromBottom(void *, int distance);
void SetSlideInFromLeft(void *, int distance);
void SetSlideOutRightAndPark(void *, int distance);
void SetSlideOutDownAndPark(void *, int distance);
void SetParkedSlideInFromTop(void *, int distance);
void SetParkedSlideInFromRight(void *, int distance);
void SetParkedSlideInFromBottom(void *, int distance);
void SetParkedSlideInFromLeft(void *, int distance);
void ShowTopNoticeSprites(CenterScene *, int);
void SetSpriteAnimParams(void *sprite, int cells, int animations, int);
void MoveCenterSprite(MenuSprite *, int x, int y);
void LoadShelf(Shelf *, int cells, int animations, int);
void SetUpShelf(Shelf *, int source, int slot, int page, BgLayer *frame, int noSlot, int firstSlot, int marksOwned);
void *OperatorNew(u32 size);
Keyboard *ConstructKeyboard(void *);
void ReplaceCenterKeyboard(Keyboard **, Keyboard *);
void LoadKeyboard(Keyboard *, int, int, int, int);
void SetKeyboardOkAnimation(Keyboard *, short animation);
void SetKeyboardCancelAnimation(Keyboard *, short animation);
void ClearMotion(void *motion);
void PushMotionKeyframe(void *motion, int time, int, int, int, int, int);
void JumpMotionToEnd(void *motion);
void LockControl(CenterScene *, MenuSprite *);
void SetSelectionMarkShape(CenterScene *, int);
void HideSelectionMarks(CenterScene *);
void StartWidgetHop(MenuSprite *);
void LoadMessageWindowThunk(void *);
void OpenMessageWindow(void *, int);
void InitCanvasSurface(CanvasSurface *, int width, int height);
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *, void *, int, int, int);
void NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, void *font, int, int);
void LoadScreenSoundGroup(void *sound, int group);
void PlayMusicOnce(void *sound, int music);

extern u8 str_Menu_Center[], str_CenterOT_NCLR[], str_CenterO0_NCLR[], str_CenterB0_NCLR[],
    str_CenterB1_NCLR[], str_CenterB0_NCGR_P[], str_CenterB1_NCGR_P[], str_CenterB3_NCGR_P[],
    str_CenterBShelf_NCGR_P[], str_CenterOT_NCGR_P[], str_CenterOB0_NCGR_P[], str_CenterOShelf_NCGR_P[],
    str_NCER[], str_NANR[], str_Center_Sort_txt[], str_CenterFrameM_NSCR[], str_CenterFrameO_NSCR[],
    str_CenterCatalogM0_NSCR[], str_CenterCatalogO_NSCR[], str_CenterCatalogM1_NSCR[],
    str_CenterTitle_NSCR[], str_Menu_Misc_ov005[], str_MBaseWindow1_NSCR_ov005[],
    str_MBaseWindow2_NSCR_ov005[];
/* The layout tables of the scene's lists. */
extern u8 gCenterCaseLayouts[], gNoticeLayouts[], gShelfInfoLayouts[], gTitleLayouts[],
    gFooterButtonLayouts[], gCardLayouts[], gPartnerRowLayouts[], gCenterFriendRowLayout[],
    gCenterFriendTabLayout[], gCenterFriendTabNumberLayout[], gChoiceLayouts[], gKindTabLayouts[],
    gStoreSpriteLayouts[], gStoreRowLayouts[], gSortRowLayouts[];
extern SpriteSetPlace gSpriteSetPlaces[]; /* the six sprite sets */
extern u8 *gCenterRoomScreenFiles[], *gCenterScreenFiles[];
extern CarrierSprite gCenterCarrierSprites[];
extern BgLayer gSubBg3;
extern u8 gMessageBank[], gSound[];
extern SceneCallback gCenterSteps[];
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline void SetText(void *string, const char *text) {
  Tag tag;
  int length = GetStringLength(string);
  StringReplaceRange(string, 0, length, text, text + strlen(text), tag);
}

static inline void AddText(void *string, const char *text) {
  Tag tag;
  int length = GetStringLength(string);
  StringReplaceRange(string, length, 0, text, text + strlen(text), tag);
}

static inline void SetPriority(MenuSprite *sprite, int priority) {
  ((SpriteAttributes *)&sprite->attributes)->priority = priority;
}

template <class T> static inline void SetLocked(T *control, int on) {
  ((ControlFlags *)&control->flags)->locked = on;
}

template <class T> static inline void SetBit4(T *control, int on) {
  ((ControlFlags *)&control->flags)->bit4 = on;
}

template <class T> static inline void SetTouchable(T *control, int on) {
  ((ControlFlags *)&control->flags)->touchable = on;
}

/* For a control that only shows something. */
template <class T> static inline void SetPassive(T *control) {
  ((ControlFlags *)&control->flags)->locked = 1;
  ((ControlFlags *)&control->flags)->bit4 = 0;
  ((ControlFlags *)&control->flags)->touchable = 0;
}

static inline void SetPosition(MenuSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

static inline void LoadAnimated(CenterScene *scene, int set, MenuSprite *sprite, void *list, int animation) {
  LoadCenterSprite(scene, set, sprite, list);
  SetSpriteAnimationIndex(sprite->image, animation);
}

/* Lists of the top screen: placed from a layout table, of the first set. */
static inline void AttachTopSprites(CenterScene *scene, void *list, MenuSprite *sprites, void *layouts,
                                    int count, int cells, int animations) {
  AttachSpriteWidgetToVector(list, sprites, layouts, count, RECEIVER(scene), cells, animations, 0);
}

static inline MenuSprite *TitleSprite(CenterScene *scene, int index) {
  return &scene->titleSprites[index];
}

static inline MenuSprite *FooterButton(CenterScene *scene, int index) {
  return &scene->footerButtons[index];
}

/* Builds the whole screen: the display settings of both screens, palettes,
 * tiles and tilemaps of Menu/Center, message bank 7, and every control,
 * which it places from the layout tables and hides. The pages show what
 * they need. Run by StartCenterScene and ResumeCenterScene. */
extern "C" void LoadCenterScreen(CenterScene *scene) {
  u8 fileName[12]; /* a std::string */
  short x, y;
  int i, j;
  MenuSprite *digit, *sprite;

  scene->focused = 0;
  FreeCenterScreen(scene);
  MI_StopDma(0);
  InitializeScenePromptControls(scene);

  /* The reset would lose both screens' busy word. */
  int mainBrightness = gScreens[SCREEN_MAIN].brightness;
  int subBrightness = gScreens[SCREEN_SUB].brightness;
  ResetScreenSettings(gScreens);
  gScreens[SCREEN_MAIN].brightness = mainBrightness;
  gScreens[SCREEN_SUB].brightness = subBrightness;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].bgPriority[2] = 0;
  SCREEN_WORD(SCREEN_SUB, 0x70) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 2;
  gScreens[SCREEN_SUB].bgPriority[0] = 3;
  gScreens[SCREEN_SUB].bg0ScreenSize = 0;
  SCREEN_WORD(SCREEN_SUB, 0x24) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x34) = 0;
  SCREEN_WORD(SCREEN_SUB, 0x4c) = 2;
  gScreens[SCREEN_SUB].bg0CharBase = 1;
  gScreens[SCREEN_SUB].bg1CharBase = 6;
  gScreens[SCREEN_SUB].bg2CharBase = 3;
  gScreens[SCREEN_SUB].bg3CharBase = 4;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ;
  SCREEN_WORD(SCREEN_MAIN, 0x68) = 0;
  gScreens[SCREEN_MAIN].bgPriority[2] = 1;
  SCREEN_WORD(SCREEN_MAIN, 0x70) = 2;
  gScreens[SCREEN_MAIN].bgPriority[0] = 3;
  gScreens[SCREEN_MAIN].bg0ScreenSize = 0;
  SCREEN_WORD(SCREEN_MAIN, 0x24) = 2;
  SCREEN_WORD(SCREEN_MAIN, 0x34) = 2;
  SCREEN_WORD(SCREEN_MAIN, 0x4c) = 2;
  gScreens[SCREEN_MAIN].bg0CharBase = 1;
  gScreens[SCREEN_MAIN].bg1CharBase = 3;
  gScreens[SCREEN_MAIN].bg2CharBase = 6;
  gScreens[SCREEN_MAIN].bg3CharBase = 1;
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  gScreens[SCREEN_MAIN].bg2CharBase = 5;
  ApplyDisplaySettings(gScreens);
  SetTilemapFormatAndSize(&gSubBg0, 1, 0);
  SetTilemapFormatAndSize(&gSubBg1, 3, 0);
  SetTilemapFormatAndSize(&gSubBg2, 3, 0);
  FillTilemapRange(&gSubBg2, 0);
  SetTilemapFormatAndSize(&gSubBg3, 2, 0);
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  SetTilemapFormatAndSize(gBgLayers, 1, 0);
  SetTilemapFormatAndSize(&gMainBg3, 2, 0);
  SetTilemapFormatAndSize(&gMainBg2, 2, 0);
  SetTilemapFormatAndSize(&gMainBg1, 2, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[3].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[1].visible = 1;
  LoadMessageBank(gMessageBank, 7);
  SetRomDirectory(str_Menu_Center);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_CenterOT_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_CenterO0_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_CenterB0_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_CenterB1_NCLR, 0);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_CenterB0_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, str_CenterB0_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_CenterB1_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, str_CenterB3_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, str_CenterBShelf_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_CenterOT_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_CenterOB0_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_CenterOShelf_NCGR_P, 0x18800, 1);

  /* The six sprite sets: <name>.NCER and <name>.NANR. */
  ClearThreeWords(fileName);
  StringReserve(fileName, 0x20);
  for (int i = 0; i < 6; i++) {
    if (scene->spriteSets[i].cellFile != 0) {
      FreeHeapLocked(scene->spriteSets[i].cellFile);
      scene->spriteSets[i].cellFile = 0;
    }
    const char *name = gSpriteSetPlaces[i].name;
    SetText(fileName, name);
    AddText(fileName, (const char *)str_NCER);
    scene->spriteSets[i].cellFile =
        (void *)LoadCellBankFile(&scene->spriteSets[i].cells, GetStringText(fileName), 0);
    if (scene->spriteSets[i].animationFile != 0) {
      FreeHeapLocked(scene->spriteSets[i].animationFile);
      scene->spriteSets[i].animationFile = 0;
    }
    SetText(fileName, name);
    AddText(fileName, (const char *)str_NANR);
    scene->spriteSets[i].animationFile =
        (void *)LoadAnimationBankFile(&scene->spriteSets[i].animations, GetStringText(fileName), 0);
  }
  StringDestruct(fileName);

  /* The pictures of the backgrounds. */
  scene->sortTableSize = 0;
  scene->sortTable = ReadFileIntoBuffer(str_Center_Sort_txt, 0, &scene->sortTableSize);
  for (int i = 0; i < 4; i++)
    LoadScreenTilemap(&scene->roomScreens[i], gCenterRoomScreenFiles[i], 0, 0);
  {
    BgLayer *board = &scene->roomScreens[CENTER_ROOM_BOARD6];
    board->visible = 1;
    FillTilemapSequence(board, 3, 6, 0xd37e, 0x1a, 5);
  }
  for (int i = 0; i < CENTER_SCREENS; i++)
    LoadScreenTilemap(&scene->screens[i], gCenterScreenFiles[i], 0, 0);
  FillTilemapSequence(&scene->screens[CENTER_SCREEN_NTD_T0], 5, 8, 0xd3c0, 0x11, 2);
  LoadScreenTilemap(&scene->frameMine, str_CenterFrameM_NSCR, 0, 0);
  LoadScreenTilemap(&scene->frameOther, str_CenterFrameO_NSCR, 0, 0);
  LoadScreenTilemap(&scene->catalogMine0, str_CenterCatalogM0_NSCR, 0, 0);
  LoadScreenTilemap(&scene->catalogOther, str_CenterCatalogO_NSCR, 0, 0);
  LoadScreenTilemap(&scene->catalogMine1, str_CenterCatalogM1_NSCR, 0, 0);
  LoadScreenTilemap(&scene->titleScreen, str_CenterTitle_NSCR, 0, 0);
  SetRomDirectory(str_Menu_Misc_ov005);
  LoadScreenTilemap(&scene->baseWindow1, str_MBaseWindow1_NSCR_ov005, 0, 0);
  LoadScreenTilemap(&scene->baseWindow2, str_MBaseWindow2_NSCR_ov005, 0, 0);
  SetTilemapFormatAndSize(&scene->buffer28B74, 2, 0);
  scene->buffer28B74.visible = 1;
  SetRomDirectory(str_Menu_Center);

  /* Top screen: the case of the product. */
  SetUpCase(&scene->packageCase, 0x25, 1, 0);
  scene->packageCase.receiver = RECEIVER(scene);
  LoadCaseCharacters(&scene->packageCase);
  LoadCasePalette(&scene->packageCase);
  AttachTopSprites(scene, &scene->packageCase, scene->caseSprites, gCenterCaseLayouts, 0x24,
                   scene->spriteSets[0].cells, scene->spriteSets[0].animations);
  SetLocked(&scene->packageCase.list, 1);
  for (int i = 0; i < 0x24; i++) {
    SetLocked(&scene->caseSprites[i], 1);
    SetTouchable(&scene->caseSprites[i], 0);
  }
  SetCaseTitleSprite(&scene->packageCase, &scene->caseSprites[0]);
  SetCaseAuthorSprite(&scene->packageCase, &scene->caseSprites[1]);
  SetCaseTitleMark(&scene->packageCase, &scene->caseSprites[2]);
  SetCaseBrandSprite(&scene->packageCase, &scene->caseSprites[4]);
  SetCaseOriginSprite(&scene->packageCase, &scene->caseSprites[3]);
  SetCaseLengthDigits(&scene->packageCase, &scene->caseSprites[5], &scene->caseSprites[6],
                      &scene->caseSprites[7]);
  for (int i = 0; i < 15; i++)
    SetPackageNumberCharacter(&scene->packageCase, i, &scene->caseSprites[i + 8]);
  for (int i = 0; i < 6; i++)
    SetCaseDateSprite(&scene->packageCase, i, &scene->caseSprites[i + 23]);
  for (int i = 0; i < 6; i++)
    SetCaseBackDigit(&scene->packageCase, i, &scene->caseSprites[i + 29]);
  SetCaseChartMark(&scene->packageCase, &scene->caseSprites[35]);
  *(short *)&scene->packageCase.list.motion[0x14] = 0x100;
  SetRomDirectory(str_Menu_Center);
  ShowCase(scene, 0, 1, 0);

  /* Top screen: signal, sign, worker, lorry, carrier and boxes. */
  for (int i = 0; i < 7; i++)
    LoadCenterSprite(scene, CENTER_SPRITES_TOP, &scene->topSprites[i], &scene->topList);
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_SIGN];
    sprite->x = 64;
    sprite->y = 18;
    SetSpriteAnimationIndex(sprite->image, 43);
  }
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_SIGNAL];
    sprite->x = 244;
    sprite->y = 12;
    SetSpriteAnimationIndex(sprite->image, 38);
    SetParkedSlideInFromRight(sprite, 48);
  }
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_WORKER];
    sprite->x = 32;
    sprite->y = 188;
    SetSpriteAnimationIndex(sprite->image, 47);
  }
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_TRUCK];
    sprite->x = 218;
    sprite->y = 148;
    SetSpriteAnimationIndex(sprite->image, 50);
    PlaceDisplayObject(sprite, 474, 148);
    MoveDisplayObjectTo(sprite, 218, 148, 12, 4);
  }
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_SPRITE4];
    sprite->x = 179;
    sprite->y = 18;
    SetControlVisibility(sprite, 0);
  }
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_CARRIER];
    SetSpriteAnimationIndex(sprite->image, 54);
    SetControlVisibility(sprite, 0);
  }
  {
    MenuSprite *sprite = &scene->topSprites[CENTER_TOP_BOXES];
    SetSpriteAnimationIndex(sprite->image, 205);
    SetControlVisibility(sprite, 0);
    sprite->y = 76;
  }
  SetLocked(&scene->topList, 1);
  SetTouchable(&scene->topList, 0);
  AttachTopSprites(scene, &scene->noticeList, scene->noticeSprites, gNoticeLayouts, 3,
                   scene->spriteSets[0].cells, scene->spriteSets[0].animations);
  ShowTopNoticeSprites(scene, 0);
  SetControlVisibility(&scene->noticeList, 0);
  SetParkedSlideInFromTop(&scene->noticeList, 192);
  scene->noticeList.receiver = RECEIVER(scene);
  SET_STEP(scene->noticeList.step, CENTER_STEP_SCROLL_TOP_NOTICE);
  SetLocked(&scene->noticeList, 1);
  AttachTopSprites(scene, &scene->shelfInfoList, scene->shelfInfoSprites, gShelfInfoLayouts, 2,
                   scene->spriteSets[0].cells, scene->spriteSets[0].animations);
  x = 19;
  y = 70;
  for (i = 0; i < 4; i++) {
    if (i == 2) {
      y += 12;
      x = 32;
    }
    digit = &scene->untilDigits[i];
    LoadCenterSprite(scene, CENTER_SPRITES_TOP, digit, &scene->shelfInfoList);
    digit->x = x;
    digit->y = y;
    x -= 9;
  }
  x = 36;
  for (i = 0; i < 3; i++) {
    digit = &scene->shippedDigits[i];
    LoadCenterSprite(scene, CENTER_SPRITES_TOP, digit, &scene->shelfInfoList);
    digit->x = x;
    digit->y = 66;
    SetControlVisibility(digit, 0);
    x -= 12;
  }
  SetControlVisibility(&scene->shelfInfoList, 0);
  SetSlideInFromLeft(&scene->shelfInfoList, 64);
  SetLocked(&scene->shelfInfoList, 1);

  /* Touch screen: the title tab and the book, the footer buttons. */
  for (int i = 0; i < 3; i++) {
    LoadCenterSprite(scene, i == 2 ? CENTER_SPRITES_STORE : CENTER_SPRITES_MAIN, &scene->titleSprites[i],
                     &scene->titleList);
    ATTACH(&scene->titleSprites[i], LAYOUT(gTitleLayouts, i));
    SetControlVisibility(&scene->titleSprites[i], 0);
    scene->titleSprites[i].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
  }
  SetPriority(&scene->titleSprites[0], 2);
  SetSlideInFromTop(TitleSprite(scene, 1), 32);
  SetControlVisibility(TitleSprite(scene, 1), 0);
  SetSlideInFromTop(TitleSprite(scene, 2), 32);
  SetControlVisibility(TitleSprite(scene, 2), 0);
  for (int i = 0; i < CENTER_BUTTONS; i++) {
    LoadCenterSprite(scene, i >= 15 && i < 23 ? CENTER_SPRITES_STORE : CENTER_SPRITES_MAIN,
                     &scene->footerButtons[i], &scene->footerList);
    ATTACH(&scene->footerButtons[i], LAYOUT(gFooterButtonLayouts, i));
    /* Every button calls its entry of footerCallbacks. */
    SET_STEP(scene->footerButtons[i].press, CENTER_STEP_PRESS_FOOTER_BUTTON);
  }
  SetParkedSlideInFromLeft(FooterButton(scene, CENTER_BUTTON_LEAVE), 48);
  SetParkedSlideInFromLeft(FooterButton(scene, CENTER_BUTTON_BACK), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_OK), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_SEND), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_REQUEST), 48);
  SetSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_SHIP), 48);
  SetSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_RECEIVE), 48);
  SetSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_DELETE), 48);
  SetSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_CHANGE), 48);
  SetSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_REGISTER_CODE), 48);
  SetSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_STAMP_OK), 48);
  SetParkedSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_NOTICE), 48);
  SetParkedSlideInFromLeft(FooterButton(scene, CENTER_BUTTON_STORE_BACK), 48);
  SetParkedSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_STORE_RECEIVE), 48);
  SetParkedSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_STORE_BIO), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_STORE_OK), 48);
  SetParkedSlideInFromBottom(FooterButton(scene, CENTER_BUTTON_STORE_ENTER), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_STORE_STAMP_OK), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_NEXT), 48);
  SetParkedSlideInFromRight(FooterButton(scene, CENTER_BUTTON_STORE_NEXT), 48);
  SetParkedSlideInFromLeft(FooterButton(scene, CENTER_BUTTON_PREVIOUS), 48);
  SetParkedSlideInFromLeft(FooterButton(scene, CENTER_BUTTON_STORE_PREVIOUS), 48);

  /* What some buttons always do; the pages set the rest. */
  scene->footerCallbacks[CENTER_BUTTON_NEXT] = gCenterSteps[CENTER_STEP_GO_FORWARD_IN_NOTICE];
  scene->footerCallbacks[CENTER_BUTTON_STORE_NEXT] =
      gCenterSteps[CENTER_STEP_PRESS_CHALLENGE_NOTICE_NEXT_2];
  scene->footerCallbacks[CENTER_BUTTON_PREVIOUS] = gCenterSteps[CENTER_STEP_GO_BACK_IN_NOTICE];
  scene->footerCallbacks[CENTER_BUTTON_STORE_PREVIOUS] =
      gCenterSteps[CENTER_STEP_PRESS_CHALLENGE_NOTICE_BACK_2];
  scene->footerCallbacks[CENTER_BUTTON_LEAVE] = gCenterSteps[CENTER_STEP_LEAVE_CENTER];

  /* The crates: a product and "Empty" behind each door, then the cards. */
  {
    MenuSprite *sprite;
    for (int j = 0; j < CENTER_CRATE_KINDS; j++) {
      for (int k = 0; k < CENTER_CRATE_SLOTS; k++) {
        MenuLayout *door = LAYOUT(gCardLayouts, (j + CENTER_CARD_DOORS) + k * 3);
        {
          sprite = &scene->crateItems[j][k].sprite;
          SetSpriteAnimParams(sprite, scene->spriteSets[CENTER_SPRITES_SHELF].cells, 0, 0x310);
          SetPosition(sprite, door->x, door->y + 5);
          SetControlVisibility(sprite, 0);
          SetPriority(sprite, 1);
          AddDisplayChild(&scene->crateList, sprite);
        }
        {
          sprite = &scene->crateEmptyMarks[j][k];
          LoadAnimated(scene, CENTER_SPRITES_MAIN, sprite, &scene->crateList, 143);
          SetPosition(sprite, door->x, door->y);
          SetControlVisibility(sprite, 0);
          SetPriority(sprite, 1);
        }
      }
    }
  }
  for (int i = 0; i < CENTER_CARDS; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->cards[i], 0);
    ATTACH(&scene->cards[i], LAYOUT(gCardLayouts, i));
    SetControlVisibility(&scene->cards[i], 0);
  }
  SetControlVisibility(&scene->cards[CENTER_CARD_CLIP], 1);
  for (int i = CENTER_CARD_HEADING; i < CENTER_CARD_CRATE_OWNER; i++)
    AddDisplayChild(&scene->paperList, &scene->cards[i]);
  for (int i = CENTER_CARD_CRATE_OWNER; i < CENTER_CARDS; i++)
    AddDisplayChild(&scene->crateList, &scene->cards[i]);
  for (int i = CENTER_CARD_DOORS; i <= CENTER_CARDS - 1; i++)
    SetPriority(&scene->cards[i], 1);
  AddDisplayChild(&scene->boardList, &scene->cards[CENTER_CARD_CLIP]);
  SetSlideOutDownAndPark(&scene->boardList, 192);
  SetSlideOutDownAndPark(&scene->paperList, 192);
  SetSlideOutRightAndPark(&scene->crateList, 256);
  scene->paperList.receiver = RECEIVER(scene);
  SET_STEP(scene->paperList.step, CENTER_STEP_SCROLL_BOARD_SCREENS_2);
  SET_STEP(scene->paperList.callbackAC, CENTER_STEP_FINISH_PAGE_SLIDE_2);
  scene->crateList.receiver = RECEIVER(scene);
  SET_STEP(scene->crateList.step, CENTER_STEP_SCROLL_BOARD_SCREENS);
  SET_STEP(scene->crateList.callbackAC, CENTER_STEP_FINISH_PAGE_SLIDE);

  /* The partner list: three names and "Be the Host". */
  for (int i = 0; i < 4; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->friendChoices[i], &scene->friendChoiceList);
    ATTACH(&scene->friendChoices[i], LAYOUT(gPartnerRowLayouts, i == 3 ? 1 : 0));
    SetControlVisibility(&scene->friendChoices[i], 1);
    scene->friendChoices[i].y += (short)(i * 20);
    SetLocked(&scene->friendChoices[i], 1);
    SetPriority(&scene->friendChoices[i], 1);
  }
  SET_STEP(scene->friendChoices[3].press, CENTER_STEP_SELECT_HOST);
  SetControlVisibility(&scene->friendChoiceList, 0);
  AddDisplayChild(&scene->paperList, &scene->friendChoiceList);

  /* The friend roster: five rows of name, mark, number and crate marks. */
  for (int i = 0; i < CENTER_FRIEND_PAGE; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->friendRows[i], &scene->friendList);
    ATTACH(&scene->friendRows[i], (MenuLayout *)gCenterFriendRowLayout);
    SetControlVisibility(&scene->friendRows[i], 1);
    scene->friendRows[i].y += (short)(i * 16);
    SetPriority(&scene->friendRows[i], 1);
    short y = scene->friendRows[i].y;
    LoadAnimated(scene, CENTER_SPRITES_MAIN, &scene->friendMarks[i], &scene->friendList, 157);
    scene->friendMarks[i].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
    SetControlVisibility(&scene->friendMarks[i], 1);
    scene->friendMarks[i].x = 0;
    scene->friendMarks[i].y = y;
    SetPassive(&scene->friendMarks[i]);
    for (int k = 0; k < 2; k++) {
      LoadAnimated(scene, CENTER_SPRITES_MAIN, &scene->friendNumbers[i][k], &scene->friendList, 34);
      scene->friendNumbers[i][k].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
      SetControlVisibility(&scene->friendNumbers[i][k], 1);
      MoveCenterSprite(&scene->friendNumbers[i][k], 0, y);
      SetPassive(&scene->friendNumbers[i][k]);
    }
    for (j = 0; j < CENTER_CRATE_KINDS; j++) {
      for (int k = 0; k < CENTER_CRATE_SLOTS; k++) {
        short x = k * (j == 0 ? 13 : 11) + 144;
        if (j >= 1)
          x += 27;
        if (j >= 2)
          x += 26;
        LoadAnimated(scene, CENTER_SPRITES_MAIN, &scene->friendCrateIcons[i][j][k], &scene->friendList,
                     j + 161);
        scene->friendCrateIcons[i][j][k].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
        SetControlVisibility(&scene->friendCrateIcons[i][j][k], 1);
        MoveCenterSprite(&scene->friendCrateIcons[i][j][k], x, y);
        SetPassive(&scene->friendCrateIcons[i][j][k]);
      }
    }
  }
  SetControlVisibility(&scene->friendList, 0);
  AddDisplayChild(&scene->paperList, &scene->friendList);

  for (int i = 0; i < 10; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->friendPageTabs[i], &scene->friendPageList);
    ATTACH(&scene->friendPageTabs[i], (MenuLayout *)gCenterFriendTabLayout);
    SetControlVisibility(&scene->friendPageTabs[i], 1);
    scene->friendPageTabs[i].x += (short)(i * 19);
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->friendPageNumbers[i], &scene->friendPageList);
    ATTACH(&scene->friendPageNumbers[i], (MenuLayout *)gCenterFriendTabNumberLayout);
    SetControlVisibility(&scene->friendPageNumbers[i], 1);
    SetLocked(&scene->friendPageNumbers[i], 1);
    scene->friendPageNumbers[i].x += (short)(i * 19);
    SetEntryAnimation(&scene->friendPageNumbers[i], 0, i);
  }
  SetControlVisibility(&scene->friendPageList, 0);
  AddDisplayChild(&scene->paperList, &scene->friendPageList);

  /* The box "Send" and the catalog "View"; the tabs of the shelf. */
  for (int i = 0; i < 2; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->choiceSprites[i], &scene->choiceList);
    ATTACH(&scene->choiceSprites[i], LAYOUT(gChoiceLayouts, i));
    SetControlVisibility(&scene->choiceSprites[i], 0);
    SetPriority(&scene->choiceSprites[i], 1);
  }
  for (int i = 0; i < 3; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->kindTabs[i], &scene->kindTabList);
    ATTACH(&scene->kindTabs[i], LAYOUT(gKindTabLayouts, i));
    SetControlVisibility(&scene->kindTabs[i], 1);
  }
  SetControlVisibility(&scene->kindTabList, 0);

  /* The NinSoft Store. */
  for (int i = 0; i < CENTER_STORE_SPRITES; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_STORE, &scene->storeSprites[i], &scene->storeList);
    ATTACH(&scene->storeSprites[i], LAYOUT(gStoreSpriteLayouts, i));
  }
  SetPriority(&scene->storeSprites[CENTER_STORE_SORT_NAME], 1);
  SetControlVisibility(&scene->storeList, 0);
  AddDisplayChild(&scene->storeList, &scene->storeDigitList);
  SetControlVisibility(&scene->storeDigitList, 0);
  SetPassive(&scene->storeDigitList);
  for (int j = 0; j < 2; j++)
    for (int k = 0; k < 2; k++)
      LoadCenterSprite(scene, CENTER_SPRITES_STORE, &scene->storeDigits[j][k], &scene->storeDigitList);
  for (int i = 0; i < 8; i++) {
    LoadCenterSprite(scene, CENTER_SPRITES_STORE, &scene->storeRows[i], &scene->storeRowList);
    ATTACH(&scene->storeRows[i], (MenuLayout *)gStoreRowLayouts);
    {
      MenuSprite *item = &scene->storeItems[i].sprite;
      SetSpriteAnimParams(item, scene->spriteSets[CENTER_SPRITES_SHELF].cells, 0, 0x310);
      SetPriority(item, 2);
      SetBit4(item, 0);
      SetTouchable(item, 0);
      AddDisplayChild(&scene->storeRowContents, item);
    }
    LoadAnimated(scene, CENTER_SPRITES_STORE, &scene->storeLoadingMarks[i], &scene->storeRowContents, 88);
    LoadAnimated(scene, CENTER_SPRITES_TEXT, &scene->storeRowSprites[i], &scene->storeRowContents, 0);
  }
  SetControlVisibility(&scene->storeRowList, 0);
  AddDisplayChild(&scene->storeRowList, &scene->storeRowContents);
  SetPassive(&scene->storeRowContents);
  for (int i = 0; i < 2; i++) {
    int x = i * 40 + 199;
    for (int j = 0; j < 2; j++) {
      for (int k = 0; k < 2; k++) {
        digit = &scene->storeCountDigits[i][j][k];
        LoadAnimated(scene, CENTER_SPRITES_STORE, digit, &scene->storeCountList, 34);
        digit->x = x - k * 5;
        digit->y = 49;
      }
      x -= 18;
    }
  }
  SetControlVisibility(&scene->storeCountList, 0);
  SetPassive(&scene->storeCountList);
  /* The Big Name Bio: the portrait and the text. */
  {
    MenuSprite *face;
    {
      MenuSprite *stamp = &scene->enteredStamp;
      LoadCenterSprite(scene, CENTER_SPRITES_STORE, stamp, 0);
      SetControlVisibility(stamp, 0);
      SetLocked(stamp, 1);
    }
    {
      face = &scene->bioFace;
      LoadAnimated(scene, CENTER_SPRITES_FACE, face, &scene->bioList, 0);
      face->x = 60;
      face->y = 66;
    }
    {
      sprite = &scene->bioText;
      LoadAnimated(scene, CENTER_SPRITES_TEXT, sprite, &scene->bioList, 0);
      ((SpriteAttributes *)&sprite->attributes)->character = 0x1c5;
      sprite->x = 160;
      sprite->y = 56;
    }
  }
  SetControlVisibility(&scene->bioList, 0);
  SetLocked(&scene->bioList, 1);

  /* The window "Game Sorting". */
  for (int i = 0; i < 3; i++) {
    short y = i * 17 + 74;
    sprite = &scene->sortRows[i];
    LoadCenterSprite(scene, CENTER_SPRITES_STORE, sprite, &scene->sortRowList);
    ATTACH(sprite, (MenuLayout *)gSortRowLayouts);
    sprite->x = 105;
    sprite->y = y;
    MenuSprite *label = &scene->sortLabels[i];
    LoadAnimated(scene, CENTER_SPRITES_STORE, label, &scene->sortRowList, i + 84);
    label->x = 105;
    label->y = y;
  }
  {
    sprite = &scene->sortArrow;
    LoadAnimated(scene, CENTER_SPRITES_STORE, sprite, &scene->sortRowList, 93);
    sprite->x = 181;
    sprite->y = 92;
    *(int *)&sprite->image[0x2c] = 0;
  }
  SetControlVisibility(&scene->sortRowList, 0);
  AddDisplayChild(&scene->sortList, &scene->sortRowList);
  SetControlVisibility(&scene->sortList, 0);

  LoadShelf(&scene->shelf, scene->spriteSets[CENTER_SPRITES_SHELF].cells,
            scene->spriteSets[CENTER_SPRITES_SHELF].animations, 0x310);
  scene->shelf.list.receiver = RECEIVER(scene);
  SetUpShelf(&scene->shelf, 0, 0, 0, &scene->catalogMine0, 0, 1, 0);
  SetControlVisibility(&scene->shelf, 0);
  /* The keyboard gets the Center's own OK and Back buttons. */
  {
    void *memory = OperatorNew(sizeof(Keyboard));
    ReplaceCenterKeyboard(&scene->keyboard, memory != 0 ? ConstructKeyboard(memory) : (Keyboard *)memory);
  }
  LoadKeyboard(scene->keyboard, 0x280, 9, 0x58, 0x38);
  {
    MenuSprite *button = &scene->keyboard->okButton;
    SetSpriteAnimParams(button, scene->spriteSets[CENTER_SPRITES_MAIN].cells,
                        scene->spriteSets[CENTER_SPRITES_MAIN].animations, 0);
    SetKeyboardOkAnimation(scene->keyboard, 59);
    button->x = 224;
    button->y = 177;
    button->touchWidth = 29;
    button->touchHeight = 16;
  }
  {
    MenuSprite *button = &scene->keyboard->cancelButton;
    SetSpriteAnimParams(button, scene->spriteSets[CENTER_SPRITES_MAIN].cells,
                        scene->spriteSets[CENTER_SPRITES_MAIN].animations, 0);
    SetKeyboardCancelAnimation(scene->keyboard, 55);
    button->x = 32;
    button->y = 177;
    button->touchWidth = 29;
    button->touchHeight = 16;
  }
  scene->keyboard->list.receiver = RECEIVER(scene);
  SetControlVisibility(scene->keyboard, 0);
  scene->keyboard->allowBlank = 0;
  AddDisplayChild(&scene->boardList, scene->keyboard);

  /* Pictures of the prompt windows: the box, the carriers, "Saving". */
  {
    MenuSprite *boxB;
    {
      MenuSprite *box = &scene->movingBox;
      LoadAnimated(scene, CENTER_SPRITES_MAIN, box, 0, 47);
      box->x = 128;
      box->y = 104;
      SetControlVisibility(box, 0);
      ((ControlFlags *)&box->flags)->touchable = 0;
      ((ControlFlags *)&box->flags)->locked = 1;
    }
    {
      boxB = &scene->movingBoxB;
      LoadAnimated(scene, CENTER_SPRITES_STORE, boxB, 0, 48);
      boxB->x = 128;
      boxB->y = 104;
      SetControlVisibility(boxB, 0);
      ((ControlFlags *)&boxB->flags)->touchable = 0;
      ((ControlFlags *)&boxB->flags)->locked = 1;
    }
  }
  {
    int i;
    int animation;
    for (i = 0; i < 12; i++) {
      MenuSprite *carrier = &scene->carriers[i];
      u8 store = gCenterCarrierSprites[i].store;
      animation = gCenterCarrierSprites[i].animation;
      LoadAnimated(scene, store != 0 ? CENTER_SPRITES_STORE : CENTER_SPRITES_MAIN, carrier,
                   &scene->carrierList, animation);
      SetTouchable(carrier, 0);
      SetLocked(carrier, 1);
    }
  }
  {
    MenuSprite *carrier;
    for (int i = 10; i < 12; i++) {
      carrier = &scene->carriers[i];
      ClearMotion(carrier->motion);
      PushMotionKeyframe(carrier->motion, 0, -1, 40, 0, 0, 1);
      PushMotionKeyframe(carrier->motion, 26, -1, 40, 0, 4, 1);
      PushMotionKeyframe(carrier->motion, 53, -1, 150, 0, 0, 0);
      JumpMotionToEnd(carrier->motion);
    }
  }
  {
    MenuSprite *carrier;
    for (int i = 8; i < 10; i++) {
      carrier = &scene->carriers[i];
      ClearMotion(carrier->motion);
      PushMotionKeyframe(carrier->motion, 0, -1, 40, 0, 0, 0);
      PushMotionKeyframe(carrier->motion, 23, -1, 40, 0, 1, 1);
      PushMotionKeyframe(carrier->motion, 27, -1, 0, 0, 1, 1);
      JumpMotionToEnd(carrier->motion);
    }
  }
  SetControlVisibility(&scene->carrierList, 0);
  {
    MenuSprite *saving = &scene->savingWindow.sprite;
    LoadAnimated(scene, CENTER_SPRITES_MAIN, saving, 0, 46);
    saving->x = 128;
    saving->y = 116;
    saving->receiver = RECEIVER(scene);
    SetControlVisibility(saving, 0);
  }
  {
    MenuSprite *saving = &scene->savingWindowB.sprite;
    LoadAnimated(scene, CENTER_SPRITES_STORE, saving, 0, 47);
    saving->x = 128;
    saving->y = 116;
    saving->receiver = RECEIVER(scene);
    SetControlVisibility(saving, 0);
  }

  /* The red frames, one per list. */
  LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->selectionMarks[0], &scene->paperList);
  LoadCenterSprite(scene, CENTER_SPRITES_MAIN, &scene->selectionMarks[1], &scene->crateList);
  LoadCenterSprite(scene, CENTER_SPRITES_STORE, &scene->selectionMarks[2], &scene->storeList);
  LoadCenterSprite(scene, CENTER_SPRITES_STORE, &scene->selectionMarks[3], &scene->sortList);
  for (int i = 0; i < 4; i++)
    LockControl(scene, &scene->selectionMarks[i]);
  SetSelectionMarkShape(scene, 0);
  HideSelectionMarks(scene);
  for (int i = 0; i < 3; i++) {
    LoadAnimated(scene, CENTER_SPRITES_MAIN, &scene->wirelessMarks[i], &scene->paperList, 168);
    LockControl(scene, &scene->wirelessMarks[i]);
  }
  {
    MenuSprite *sprites = scene->topSprites;
    StartWidgetHop(&sprites[CENTER_TOP_WORKER]);
  }
  scene->control28480.receiver = RECEIVER(scene);
  SetLocked(&scene->control28480, 1);
  scene->control28548.receiver = RECEIVER(scene);
  SET_STEP(scene->control28548.step, CENTER_STEP_DO_NOTHING);
  SetLocked(&scene->control28548, 1);
  SetBit4(&scene->control28548, 0);
  SetLocked(&scene->control28610, 1);
  SetBit4(&scene->control28610, 0);
  scene->control286D8.receiver = RECEIVER(scene);
  SET_STEP(scene->control286D8.step, CENTER_STEP_UPDATE_CASE_PREVIEW);
  SetLocked(&scene->control286D8, 1);
  SetBit4(&scene->control286D8, 0);
  scene->fade.receiver = RECEIVER(scene);
  scene->fade.flag21 = 1;
  SetLocked(&scene->fade, 1);
  {
    void *children[24] = {
        &scene->kindTabList, &scene->packageCase, &scene->shelf, &scene->choiceList, &scene->bioList,
        &scene->enteredStamp, &scene->storeList, &scene->storeCountList, &scene->storeRowList,
        &scene->crateList, &scene->paperList, &scene->boardList, &scene->footerList, &scene->titleList,
        &scene->carrierList, &scene->movingBoxB, &scene->movingBox, &scene->savingWindowB,
        &scene->savingWindow, &scene->control28548, &scene->control286D8, &scene->shelfInfoList,
        &scene->noticeList, &scene->topList};
    for (int i = 0; i < CHILD_COUNT(children); i++)
      AddDisplayChild(&scene->root, children[i]);
  }
  {
    void *children[5] = {&scene->control28480, &scene->root, &scene->base.promptList,
                         &scene->sortList, &scene->fade};
    for (int i = 0; i < CHILD_COUNT(children); i++)
      AddDisplayChild(&scene->base.control, children[i]);
  }

  LoadMessageWindowThunk(scene->base.messageWindow);
  OpenMessageWindow(scene->base.messageWindow, 0x18);

  /* The images texts are drawn into. */
  InitCanvasSurface(&scene->text28B88.image, 26, 5);
  NNS_G2dCharCanvasInitForBG(&scene->text28B88.charCanvas, scene->text28B88.image.pixels, 26, 5, 4);
  NNS_G2dTextCanvasInit(&scene->text28B88.textCanvas, &scene->text28B88.charCanvas, gFont, 0, 0);
  ((MenuCharCanvasMethods *)scene->text28B88.charCanvas.methods)->clear(&scene->text28B88.charCanvas, 0);
  InitCanvasSurface(&scene->text28BD8.image, 32, 20);
  NNS_G2dCharCanvasInitForBG(&scene->text28BD8.charCanvas, scene->text28BD8.image.pixels, 32, 20, 4);
  NNS_G2dTextCanvasInit(&scene->text28BD8.textCanvas, &scene->text28BD8.charCanvas, gFont, 0, 2);
  ((MenuCharCanvasMethods *)scene->text28BD8.charCanvas.methods)->clear(&scene->text28BD8.charCanvas, 0);
  InitCanvasSurface(&scene->text28C28.image, 16, 2);
  NNS_G2dCharCanvasInitForBG(&scene->text28C28.charCanvas, scene->text28C28.image.pixels, 16, 2, 4);
  NNS_G2dTextCanvasInit(&scene->text28C28.textCanvas, &scene->text28C28.charCanvas, gFont, 0, 2);
  ((MenuCharCanvasMethods *)scene->text28C28.charCanvas.methods)->clear(&scene->text28C28.charCanvas, 0);
  InitCanvasSurface(&scene->text28C78.image, 17, 2);
  NNS_G2dCharCanvasInitForBG(&scene->text28C78.charCanvas, scene->text28C78.image.pixels, 17, 2, 4);
  NNS_G2dTextCanvasInit(&scene->text28C78.textCanvas, &scene->text28C78.charCanvas, gFont, 0, 0);
  ((MenuCharCanvasMethods *)scene->text28C78.charCanvas.methods)->clear(&scene->text28C78.charCanvas, 0);
  SetRomDirectory(str_Menu_Center);
  LoadScreenSoundGroup(gSound, 0x12);
  PlayMusicOnce(gSound, 0x15f);
  scene->loaded = 1;
  for (int i = 0; i < 8; i++)
    gBgLayers[i].visible = 1;
}
