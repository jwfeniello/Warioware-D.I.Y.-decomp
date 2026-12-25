#include "wwdiy/comic_player.h"
#include "wwdiy/save.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null; &scene->base.control compiles differently. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct ComicPlayerScene : SceneHead, SceneControlBase {};
typedef void (ComicPlayerScene::*ComicPlayerStep)();
typedef void (SceneControlBase::*ControlStep)();
#define RECEIVER(scene) static_cast<SceneControlBase *>((ComicPlayerScene *)(scene))
/* Entry `index` of gComicSteps as a callback of the control base. */
#define COMIC_CALLBACK(index) static_cast<ControlStep>(((ComicPlayerStep *)gComicSteps)[index])
#define SET_CALLBACK(field, index) (*(ControlStep *)&(field) = COMIC_CALLBACK(index))

/* The virtual functions of the sprites and widgets; 14 gives one its layout
 * record and the receiver of its callbacks. */
struct WidgetVirtuals {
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
  virtual void attach(void *layout, void *receiver);
};

extern "C" {
void ReleaseComicPlayerResources(ComicPlayer *);
void InitializeScenePromptControls(ComicPlayer *);
void SetRomDirectory(void *path);
void *LoadFile(void *path, int flags);
void NNS_G2dFontInitAuto(void *font, void *file);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int offset);
void LoadPaletteFile(void *palette, void *path, int offset);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void ResetBackgroundLayers(BgLayer *);
void AllocateTilemapCells(void *map, unsigned size);
void ClearAllBgLayers(BgLayer *);
void ConstructTilemap(void *map);
void LoadScreenTilemap(void *map, void *path, int, int);
void SetTilemapPalette(void *map, int palette);
void CopyWholeTilemap(void *to, int, void *from);
void DestructTilemap(void *map);
int LoadCellBankFile(int *cells, void *path, int);
int LoadAnimationBankFile(int *animations, void *path, int);
void ClearVramTile(int target, int tile);
int AddDisplayChild(void *list, void *child);
void ClearMotion(void *motion);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve);
void PushMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve, int flags);
void SetMotionReverse(void *control, int reverse);
void JumpObjectMotionToEnd(void *control);
void DrawComicTitlePage(ComicPlayer *);
void AttachSpriteWidgetToVector(void *list, void *sprites, void *layouts, int count, void *receiver,
                                int cells, int animations, int);
void SetSpriteAnimParams(void *sprite, int cells, int animations, int);
void SetSpriteAnimationIndex(void *image, short animation);
void SetControlVisibility(void *control, int visible);
void UpdateTransferCountDisplay(ComicPlayer *);
void SetParkedSlideInFromLeft(void *control, int distance);
void SetParkedSlideInFromRight(void *control, int distance);
void SetComicButtonsActive(ComicPlayer *, int active);
void DrawComicPanel(ComicPlayer *);
u32 NextMicrogameRandomValue(void *random);
int LoadScreenSoundGroup(void *sound, int group);
int IsSaveFlag2ClearOrEditLocked(void);
void PlaySoundIfEnabled(void *effects, u16 sound);

extern SaveManagerHigh gSaveManagerHigh;
extern u8 gRandom[], gSound[];
extern u16 gComicStartJingles[];
/* Layout records of the title's sprite, the two buttons, the touch area and
 * the page number. */
extern u8 SetUpComicPlayer_data_021df99c[], target_021dfb20[], target_021dfae0[],
    SetUpComicPlayer_data_021df95c[];
extern u8 str_Common_ov028[], str_OrderFont24_NFTR_ov028[], str_OrderFont16_NFTR_ov028[],
    str_Menu_MPlay[], str_MPlayB_NCLR[], str_MPlayO_NCLR[], str_MPlayBTitle_NCLR[],
    str_MPlayB_NCGR_P[], str_MPlayBTitle_NCGR_P[], str_MPlayO_NCGR_P[], str_MPlayTitle_NSCR[],
    str_MPlayCanvas_NSCR[], str_MPlay_NCER[], str_MPlay_NANR[];
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define COMIC_PLAYER_SOUNDS 0x3c

#pragma always_inline on
/* Gives a control a motion of 8 frames in place, whose last key has flag 1. */
static inline void SetStillMotion(void *control) {
  u8 *motion = (u8 *)control + OFFSET_OF(MenuList, motion);
  ClearMotion(motion);
  PushMotionKeyframe(motion, 0, -1, 0, 0, 0, 0);
  PushMotionKeyframe(motion, 8, -1, 0, 0, 0, 1);
}

/* Builds the comic player: loads its pictures and both fonts, writes the
 * comic's title and subtitle in the comic's own colours, puts the buttons out
 * of the way, draws the first page and picks the jingle at random. */
extern "C" void SetUpComicPlayer(ComicPlayer *scene) {
  ReleaseComicPlayerResources(scene);
  InitializeScenePromptControls(scene);
  scene->comic = (u8 *)gSaveManagerHigh.writeRecord;
  SetRomDirectory(str_Common_ov028);
  scene->font24File = LoadFile(str_OrderFont24_NFTR_ov028, 0);
  NNS_G2dFontInitAuto(scene->font24, scene->font24File);
  scene->font16File = LoadFile(str_OrderFont16_NFTR_ov028, 0);
  NNS_G2dFontInitAuto(scene->font16, scene->font16File);

  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_MAIN].bgPriority[2] = 1;
  gScreens[SCREEN_SUB].bg2CharBase = 3;
  gScreens[SCREEN_SUB].bg3CharBase = 5;
  SCREEN_WORD(SCREEN_SUB, 0x34) = 2;
  SCREEN_WORD(SCREEN_MAIN, 0x04) = 0;
  gScreens[SCREEN_MAIN].layers =
      SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_MAIN].bgPriority[0] = 3;
  gScreens[SCREEN_MAIN].bgPriority[2] = 0;
  SCREEN_WORD(SCREEN_MAIN, 0x70) = 2;
  gScreens[SCREEN_MAIN].bg2CharBase = 3;
  gScreens[SCREEN_MAIN].bg3CharBase = 5;
  SCREEN_WORD(SCREEN_MAIN, 0x34) = 2;
  ApplyDisplaySettings(gScreens);

  SetRomDirectory(str_Menu_MPlay);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG,
                           str_MPlayB_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                           str_MPlayO_NCLR, 0);
  LoadPaletteFile(&scene->palette, str_MPlayBTitle_NCLR, 0);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0,
                            str_MPlayB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2,
                            str_MPlayBTitle_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE, str_MPlayO_NCGR_P, 0, 1);
  InitCanvasSurface(&scene->canvas, 24, 16);
  scene->canvas.format = 0;

  ResetBackgroundLayers(gBgLayers);
  AllocateTilemapCells(&gSubBg2, 2);
  AllocateTilemapCells(&gMainBg2, 2);
  ClearAllBgLayers(gBgLayers);
  gBgLayers[4].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  gBgLayers[0].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[3].visible = 1;
  {
    u8 title[0x14]; /* a tilemap */
    ConstructTilemap(title);
    LoadScreenTilemap(title, str_MPlayTitle_NSCR, 0, 0);
    SetTilemapPalette(title, 3);
    CopyWholeTilemap(&gSubBg2, 0, title);
    CopyWholeTilemap(&gMainBg2, 0, title);
    LoadScreenTilemap(scene->frameTilemap, str_MPlayCanvas_NSCR, 0, 0);
    DestructTilemap(title);
  }
  scene->sprites.files[0] = (void *)LoadCellBankFile(&scene->sprites.cells, str_MPlay_NCER, 0);
  scene->sprites.files[1] =
      (void *)LoadAnimationBankFile(&scene->sprites.animations, str_MPlay_NANR, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);

  /* The title page: it scrolls off with BG2 (COMIC_STEP_SCROLL), a screen's
   * height in 12 frames. */
  scene->list2EC8.receiver = RECEIVER(scene);
  AddDisplayChild(&scene->list2EC8, &scene->titleText);
  AddDisplayChild(&scene->list2EC8, &scene->subtitleText);
  {
    u8 *motion = scene->list2EC8.motion;
    ClearMotion(motion);
    PushShownMotionKeyframe(motion, 0, -1, 0, 0, 1);
    PushShownMotionKeyframe(motion, 12, -1, 0, 192, 0);
  }
  SetMotionReverse(&scene->list2EC8, 0);
  JumpObjectMotionToEnd(&scene->list2EC8);
  SET_CALLBACK(scene->list2EC8.step, COMIC_STEP_SCROLL);
  SET_CALLBACK(scene->list2EC8.done, COMIC_STEP_SHOW_BUTTONS);
  SET_CALLBACK(scene->list2EC8.callbackAC, 7);
  DrawComicTitlePage(scene);
  AttachSpriteWidgetToVector(&scene->titleList, &scene->titleSprite, SetUpComicPlayer_data_021df99c,
                             1, RECEIVER(scene), scene->sprites.cells, scene->sprites.animations, 0);
  scene->titleList.receiver = RECEIVER(scene);
  SetStillMotion(&scene->titleList);
  AddDisplayChild(&scene->list2EC8, &scene->titleList);

  SetSpriteAnimParams(&scene->transferCount, scene->sprites.cells, scene->sprites.animations, 0);
  scene->transferCount.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
  SetSpriteAnimationIndex(scene->transferCount.image, 17);
  scene->transferCount.attributes &= ~0xc00;
  scene->transferCount.x = 244;
  scene->transferCount.y = 12;
  SetControlVisibility(&scene->transferCount, 0);
  UpdateTransferCountDisplay(scene);

  AttachSpriteWidgetToVector(&scene->buttonList, scene->buttons, target_021dfb20, 2, RECEIVER(scene),
                             scene->sprites.cells, scene->sprites.animations, 0);
  scene->buttonList.receiver = RECEIVER(scene);
  SetParkedSlideInFromLeft(&scene->buttons[0], 48);
  SetParkedSlideInFromRight(&scene->buttons[1], 48);
  SetComicButtonsActive(scene, 0);

  /* The touch area that turns the page. */
  ((WidgetVirtuals *)&scene->widget2B20)->attach(target_021dfae0, RECEIVER(scene));
  SET_CALLBACK(scene->widget2B20.step, COMIC_STEP_KEY_NEXT);
  {
    u8 *motion = scene->widget2B20.motion;
    ClearMotion(motion);
    PushMotionKeyframe(motion, 0, -1, 0, 0, 0, 0);
    PushMotionKeyframe(motion, 8, -1, 0, 0, 0, 1);
  }
  SetSpriteAnimParams(&scene->pageNumber, scene->sprites.cells, scene->sprites.animations, 0);
  ((WidgetVirtuals *)&scene->pageNumber)->attach(SetUpComicPlayer_data_021df95c, RECEIVER(scene));

  AddDisplayChild(&scene->base.control, &scene->list2EC8);
  AddDisplayChild(&scene->base.control, &scene->widget2B20);
  AddDisplayChild(&scene->base.control, &scene->buttonList);
  AddDisplayChild(&scene->base.control, &scene->pageNumber);
  AddDisplayChild(&scene->base.control, &scene->transferCount);
  AddDisplayChild(&scene->base.control, &scene->fade);
  scene->fade.receiver = RECEIVER(scene);
  scene->fade.flag21 = 1;
  DrawComicPanel(scene);
  scene->jingle = NextMicrogameRandomValue(gRandom) & (COMIC_JINGLES - 1);
  LoadScreenSoundGroup(gSound, COMIC_PLAYER_SOUNDS);
  if (IsSaveFlag2ClearOrEditLocked())
    PlaySoundIfEnabled(scene->sound, gComicStartJingles[scene->jingle]);
}
