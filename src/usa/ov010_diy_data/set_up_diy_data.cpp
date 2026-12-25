#include "wwdiy/diy_data.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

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
struct DiyDataScene : SceneHead, SceneControlBase {};
typedef void (DiyDataScene::*DiyDataStep)();
typedef void (SceneControlBase::*ControlStep)();
#define RECEIVER(data) static_cast<SceneControlBase *>((DiyDataScene *)(data))
/* Entry `index` of gDiyDataHandlers as a callback of the control base. */
#define DIY_DATA_CALLBACK(index) static_cast<ControlStep>(((DiyDataStep *)gDiyDataHandlers)[index])

/* The first virtual functions of the sprites; 4 sends one an event. */
struct SpriteVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void onEvent(int event);
};

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
  u16 character : 12, palette : 4;
};

extern "C" {
void ReleaseDiyDataResources(DiyData *);
void InitializeScenePromptControls(DiyData *);
void LoadMessageBank(void *bank, int index);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
int GetPaletteIndexForTarget(int target);
int LoadPaletteFile(PaletteBuffer *, void *path, int offset);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void AttachSpriteWidgetToVector(MenuList *, MenuSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void SetControlVisibility(MenuSprite *, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void StartDisplayFade(SceneFade *, int, int frames, int, int);
void *GetMessageString(void *bank, int message);
void DisplayDecimalDigits(DiyData *, u32 value, int digits, int first);
int UpdateMedals(SaveManager *);
int IsMedalLocked(DiyData *, long medal);
int IsMedalNew(DiyData *, long medal);
int IsMedalRewarded(DiyData *, long medal);
void ShowMedalDetails(DiyData *);
void WriteSaveAndWait(SaveManager *);
void SizePromptToText(DiyData *, void *tilemap, void *text, int, int, int, int, int);
void ShowPromptSingleA(DiyData *, ControlStep onClose, ControlStep onOpen);

extern u8 gMessageBank[], str_Menu_OData[], str_ODataB0_NCLR[], str_ODataT0_NCLR[], str_ODataO_NCLR[],
    str_ODataB0_NCGR_P[], str_ODataT1_NCGR_P[], str_ODataT0_NCGR_P[], str_ODataO_NCGR_P[],
    str_ODataBBox_NSCR[], str_ODataBWall_NSCR[], str_ODataTFrame_NSCR[], str_ODataTWall_NSCR[],
    str_OData_NCER[], str_OData_NANR[], str_Menu_Misc_ov010[], str_MBaseWindow1_NSCR_ov010[];
/* The layout tables of the scene's lists. */
extern u8 SetUpDiyData_data_021e0328[], SetUpDiyData_data_021e0128[], target_021e2190[],
    target_021e1ed8[], target_021e1d50[];
extern u8 gMedalStates[];
extern signed char gMedalRewardIcons[];
extern SceneCallback gDiyDataHandlers[];
extern ControlStep gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define LOAD_PALETTE(target, path) LoadPaletteFile(&PaletteFor(target), path, 0)

static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

static inline void SetAnimation(MenuSprite *sprite, int animation) {
  SetSpriteAnimationIndex(sprite->image, animation);
}

static inline void SetPalette(MenuSprite *sprite, int palette) {
  ((SpriteAttributes *)&sprite->attributes)->palette = palette;
}

/* Medal i's sprites in the grid: its frame is sprite i, then come its picture
 * and its "new" mark (the cursor is sprite DIY_DATA_MEDALS). */
#define MEDAL_PICTURE (DIY_DATA_MEDALS + 1)
#define MEDAL_NEW_MARK (2 * DIY_DATA_MEDALS + 1)
#define MEDALS_SHOWN 31 /* the first page's; the others are hidden */

/* Builds the D.I.Y. Data screen: loads its pictures and messages, attaches
 * its lists and sprites, writes the counts it shows from the save data (each
 * up to the largest its digits can show), hands out the medals earned since
 * and shows them. When all are earned it says so once. */
extern "C" void SetUpDiyData(DiyData *data) {
  ReleaseDiyDataResources(data);
  InitializeScenePromptControls(data);
  LoadMessageBank(gMessageBank, DIY_DATA_MESSAGE_BANK);
  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x20) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x30) = 4;
  gScreens[SCREEN_MAIN].bgPriority[0] = 1;
  gScreens[SCREEN_MAIN].bgPriority[2] = 2;
  gScreens[SCREEN_SUB].bgPriority[0] = 1;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 2;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_OBJ;
  ApplyDisplaySettings(gScreens);

  SetRomDirectory(str_Menu_OData);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_ODataB0_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_ODataT0_NCLR);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_ODataO_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_ODataO_NCLR);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_ODataB0_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_ODataT1_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, str_ODataT0_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_ODataO_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_ODataO_NCGR_P, 0, 1);
  ResetBackgroundLayers(gBgLayers);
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
  LoadScreenTilemap(gBgLayers, str_ODataBBox_NSCR, 0, 0);
  LoadScreenTilemap(&gMainBg2, str_ODataBWall_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg0, str_ODataTFrame_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg1, str_ODataTWall_NSCR, 0, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  data->sprites.files[0] = (void *)LoadCellBankFile(&data->sprites.cells, str_OData_NCER, 0);
  data->sprites.files[1] = (void *)LoadAnimationBankFile(&data->sprites.animations, str_OData_NANR, 0);
  SetRomDirectory(str_Menu_Misc_ov010);
  LoadScreenTilemap(data->windowTilemap, str_MBaseWindow1_NSCR_ov010, 0, 0);

  AttachSpriteWidgetToVector(&data->statList, data->statDigits, SetUpDiyData_data_021e0328, DIY_DATA_STAT_DIGITS, RECEIVER(data),
                             data->sprites.cells, data->sprites.animations, 0);
  AttachSpriteWidgetToVector(&data->detailList, data->detail, SetUpDiyData_data_021e0128, DIY_DATA_DETAIL_SPRITES, RECEIVER(data),
                             data->sprites.cells, data->sprites.animations, 0);
  AttachSpriteWidgetToVector(&data->gridList, data->gridSprites, target_021e2190, 3 * DIY_DATA_MEDALS + 1, RECEIVER(data),
                             data->sprites.cells, data->sprites.animations, 0);
  AttachSpriteWidgetToVector(&data->pageList, data->pageSprites, target_021e1ed8, 3, RECEIVER(data),
                             data->sprites.cells, data->sprites.animations, 0);
  AttachSpriteWidgetToVector(&data->buttonList, data->buttons, target_021e1d50, 2, RECEIVER(data),
                             data->sprites.cells, data->sprites.animations, 0);
  AddDisplayChild(&data->base.control, &data->statList);
  AddDisplayChild(&data->base.control, &data->detailList);
  AddDisplayChild(&data->base.control, &data->gridList);
  AddDisplayChild(&data->base.control, &data->pageList);
  AddDisplayChild(&data->base.control, &data->buttonList);
  AddDisplayChild(&data->base.control, &data->base.promptList);
  AddDisplayChild(&data->base.control, &data->fade);
  data->fade.receiver = RECEIVER(data);
  data->fade.flag21 = 1;

  /* The statistics on the top screen. */
  u32 comics, records, games;
  games = gSaveManager.record.creationsShipped.words[0];
  records = gSaveManager.record.creationsShipped.words[1];
  comics = gSaveManager.record.creationsShipped.words[2];
  u32 total = games + records + comics;
  u32 sold = gSaveManager.record.brandCopiesSold;
  if (sold > 999999)
    sold = 999999;
  DisplayDecimalDigits(data, sold, 6, DIY_DATA_STAT_2CAC);
  if (total > 99999)
    total = 99999;
  DisplayDecimalDigits(data, total, 5, DIY_DATA_STAT_TOTAL);
  if (games > 9999)
    games = 9999;
  DisplayDecimalDigits(data, games, 4, DIY_DATA_STAT_GAMES);
  if (records > 9999)
    records = 9999;
  DisplayDecimalDigits(data, records, 4, DIY_DATA_STAT_RECORDS);
  if (comics > 9999)
    comics = 9999;
  DisplayDecimalDigits(data, comics, 4, DIY_DATA_STAT_COMICS);
  u32 challenges = gSaveManager.record.challengesEntered;
  if (challenges > 999)
    challenges = 999;
  DisplayDecimalDigits(data, challenges, 3, DIY_DATA_STAT_2CC8);
  u32 jobGames = gSaveManager.record.jobGamesShipped;
  if (jobGames > 999)
    jobGames = 999;
  DisplayDecimalDigits(data, jobGames, 3, DIY_DATA_STAT_2CBC);
  u32 connections = gSaveManager.record.friendConnections;
  if (connections > 9999)
    connections = 9999;
  DisplayDecimalDigits(data, connections, 4, DIY_DATA_STAT_2CC0);

  if (UpdateMedals(&gSaveManager))
    gSaveManager.dirty = 1;
  data->page = 0;
  data->selectedMedal = 0;
  SetControlVisibility(&data->previousPage, 0);
  data->scrollX = 0;
  data->scrollFrom = 0;
  data->scrollTo = 0;
  data->scrollFrames = 0;
  SCREEN_WORD(SCREEN_MAIN, 0xb8) = 0;

  int allEarned = 1;
  long i;
  MenuSprite *mark;
  for (i = 0; i < DIY_DATA_MEDALS; i++) {
    if (IsMedalLocked(data, i)) {
      SetAnimation(&data->gridSprites[i], DIY_DATA_ANIM_LOCKED_FRAME);
      allEarned = 0;
    }
    if (IsMedalNew(data, i)) {
      data->medalNew[i] = 1;
      mark = &data->gridSprites[i + MEDAL_NEW_MARK];
      SetControlVisibility(mark, 1);
    } else {
      data->medalNew[i] = 0;
      mark = &data->gridSprites[i + MEDAL_NEW_MARK];
      SetControlVisibility(mark, 0);
    }
    if (i > MEDALS_SHOWN - 1) {
      SetControlVisibility(&data->gridSprites[i], 0);
      SetControlVisibility(&data->gridSprites[i + MEDAL_PICTURE], 0);
      SetControlVisibility(mark, 0);
    }
  }

  /* The first medal is selected, so it does not stay new. */
  if (IsMedalNew(data, 0)) {
    u8 *state = gMedalStates;
    if (*state == MEDAL_EARNED_NEW)
      gSaveManager.SetMedal(0, MEDAL_EARNED);
    if (*state == MEDAL_CHECKED_NEW)
      gSaveManager.SetMedal(0, MEDAL_CHECKED);
    if (*state == MEDAL_REWARDED_NEW)
      gSaveManager.SetMedal(0, MEDAL_REWARDED);
    gSaveManager.dirty = 1;
  }
  SetControlVisibility(&data->rewardIcon, 0);
  if (IsMedalRewarded(data, 0)) {
    int icon = gMedalRewardIcons[data->selectedMedal];
    if (icon >= 0) {
      SetSpriteAnimationIndex(data->rewardIcon.image, (short)(icon + DIY_DATA_ANIM_REWARD));
      SetControlVisibility(&data->rewardIcon, 1);
    }
  }
  SetPalette(&data->detailTitle, 3);
  SetPalette(&data->detailLines[0], 3);
  SetPalette(&data->detailLines[1], 3);
  ((SpriteVirtuals *)&data->detail[DIY_DATA_DETAIL_PANEL])->onEvent(0xe000);
  ShowMedalDetails(data);

  if (gSaveManager.dirty)
    WriteSaveAndWait(&gSaveManager);
  StartDisplayFade(&data->fade, 1, 16, 1, 1);
  *(ControlStep *)&data->fade.done = gNoCallback;
  if (allEarned && !(gSaveManager.record.flags & DIY_DATA_SAVE_FLAG_ALL_MEDALS)) {
    SizePromptToText(data, data->windowTilemap,
                     GetMessageString(gMessageBank, DIY_DATA_MESSAGE_ALL_MEDALS), 0x200, 1, 11, 12, 20);
    ShowPromptSingleA(data, DIY_DATA_CALLBACK(DIY_DATA_HANDLER_ALL_MEDALS_SHOWN), gNoCallback);
  }
}
