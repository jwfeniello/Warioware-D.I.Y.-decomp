#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
#include "wwdiy/save_access.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

/* The scene as the callbacks see it: their receiver is the control at 0x38. */
struct SceneHead {
  u8 pad0[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct PlayScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (PlayScene::*PlayStepFunction)();
#define RECEIVER(play) static_cast<SceneControlBase *>((PlayScene *)(play))
#define SET_STEP(field, index) (*(ControlStep *)&(field) = static_cast<ControlStep>(((PlayStepFunction *)gPlaySteps)[index]))
/* A step that is a function of the control itself (0200fc40). */
#define SET_CONTROL_STEP(field, index) (*(ControlStep *)&(field) = ((ControlStep *)gPlaySteps)[index])

/* The display object of the runtime (MicrogamePlay.display). */
struct PlayDisplay {
  virtual void slot0();
  virtual void slot1();
  virtual void setUp();
  u8 pad4[0x10 - 0x4];
  int unknown10;
  int unknown14;
  u8 pad18[0x10E0 - 0x18];
  void *list; /* 0x10E0 the widget list its objects go to */
  u8 pad10E4[0x1180 - 0x10E4];
  short sounds[2]; /* 0x1180 by the stage, -1 for none: probably of a won and a lost game */
};
#define DISPLAY(play) ((PlayDisplay *)(play)->display)

/* The cells and animations of the stage pictures. */
#define SET_PICTURES play->sprites[PLAY_SPRITES_SETS].cells, play->sprites[PLAY_SPRITES_SETS].animations
/* The games of the set on the two screens. */
#define CARTRIDGES 24
#define CARTRIDGE_FALL 24 /* ticks from its release until it is gone */

extern "C" {
void SetRomDirectory(const char *);
void LoadObjCharFile(int target, const char *, int offset, int);
void LoadCanvasCharFileWithFormat(CanvasSurface *, const char *, int, int);
void LoadCanvasCharFile(CanvasSurface *, const char *, int, int);
void LoadPaletteFile(void *, const char *, int);
void LoadPaletteFileToBuffer(void *, const char *, int, int first, int bytes);
void CopyPaletteRange(void *, int offset, void *, int sourceOffset, int bytes);
int CopyPalette(void *palette, int offset, void *);
int LoadPaletteFileForTarget(void *palettes, int target, const char *, int);
void LoadScreenTilemap(void *, const char *, int, int);
void AddTilemapPalette(void *, int palette);
void ResetBackgroundLayers(BgLayer *);
void ResetAllBackgroundLayers(BgLayer *);
void ResetMicrogameRuntime(MicrogameRuntime *, int seed);
void SetRuntimeTempo(MicrogameRuntime *, int tempo);
u32 NextMicrogameRandomValue(RandomState *);
void *LoadFile(const char *, int);
unsigned long LoadCellBankFile(int *, const char *, int);
unsigned long LoadAnimationBankFile(int *, const char *, int);
int GetPaletteIndexForTarget(int);
int AddDisplayChild(void *, void *);
void SetControlVisibility(void *, int);
void SetSpriteAnimParams(void *, int cells, int animations, int);
void SetSpriteAnimationIndex(void *image, int);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int);
void StartDisplayFade(SceneFade *, int mode, int frames, int, int);
void NNS_G2dFontInitAuto(void *font, void *file);
void AllocSoundHeaps(u8 *);
void LoadSoundGroupIntoHeap(u8 *, int, int);
bool LoadCreationHeader(SaveManager *, u32 *header, int kind, int source, int slot);
void DropSetCartridge(MicrogamePlay *, PlayButton *leaving, PlayButton *entering, u32 *header, int hold, int end);
void ResetPlayRoundList(PlayRoundList *);
void ShutdownSceneThread(MicrogamePlay *);
void StartPlayOpening(MicrogamePlay *);
extern u8 gSound[];
extern SaveManagerHigh gSaveManagerHigh;
/* By the save index of a game of PLAY_MODE_SLOT_8: whether its display keeps the sounds. */
extern const u8 gSlot8KeepsSounds[];
extern const char target_021e7ddc[], str_GPBaseOTVF_NCGR_P[], str_GPBaseFB0_NCGR_P[],
    str_GPBaseFT0_NCGR_P[], str_GPBaseBTVF0_NCGR_P[], str_GPBaseBWTVF2_NCGR_P[],
    str_GPBaseBWTVF1_NCGR_P[], str_GPBaseBWTVF0_NCGR_P[], str_GPBaseOB_NCGR_P[], str_GPBaseB_NCLR[],
    str_GPBaseO_NCLR[], str_GPBaseFB_NCLR[], str_GPBaseFT_NCLR[], str_GPBaseFont_NCLR[],
    str_GPBaseBTVF_NCLR[], str_GPBaseBWTVF2_NCLR[], str_GPBaseBWTVF1_NCLR[], str_GPBaseBWTVF0_NCLR[],
    str_GPBaseFB0_NSCR[], str_GPBaseFT0_NSCR[], str_GPBaseTVF0_NSCR[], str_GPBaseWTVF2_NSCR[],
    str_GPBaseWTVF1_NSCR[], str_GPBaseWTVF0_NSCR[], str_GPBaseB_NCER[], str_GPBaseB_NANR[],
    str_GPBaseT_NCER[], str_GPBaseT_NANR[], str_GPBaseTVF_NCER[], str_GPBaseTVF_NANR[],
    str_GPBaseOTVF_NCLR[], str_Menu_Shop_ov020[], str_ShopO_Shelf_NCGR_P_ov020[],
    str_ShopO_Shelf_NCER_ov020[], str_ShopO_Shelf_NANR_ov020[], str_Common_ov020[],
    str_OrderFont24_NFTR_ov020[], str_OrderFont16_NFTR_ov020[];
}

/* The files. */
#define DIR_PLAY target_021e7ddc                          /* "Menu/GPB" */
#define FILE_SPRITE_TILES str_GPBaseOTVF_NCGR_P           /* "GPBaseOTVF.NCGR.P" */
#define FILE_FRAME_MAIN_TILES str_GPBaseFB0_NCGR_P        /* "GPBaseFB0.NCGR.P" */
#define FILE_FRAME_SUB_TILES str_GPBaseFT0_NCGR_P         /* "GPBaseFT0.NCGR.P" */
#define FILE_STAGE_TILES str_GPBaseBTVF0_NCGR_P           /* "GPBaseBTVF0.NCGR.P": stages 0-4 */
#define FILE_SET_TILES str_GPBaseBWTVF2_NCGR_P            /* "GPBaseBWTVF2.NCGR.P": the other sets */
#define FILE_THREE_TILES str_GPBaseBWTVF1_NCGR_P          /* "GPBaseBWTVF1.NCGR.P": PLAY_MODE_THREE */
#define FILE_OTHER_TILES str_GPBaseBWTVF0_NCGR_P          /* "GPBaseBWTVF0.NCGR.P": the other modes */
#define FILE_OBJECT_TILES str_GPBaseOB_NCGR_P             /* "GPBaseOB.NCGR.P" */
#define FILE_BG_COLORS str_GPBaseB_NCLR                   /* "GPBaseB.NCLR" */
#define FILE_OBJ_COLORS str_GPBaseO_NCLR                  /* "GPBaseO.NCLR" */
#define FILE_FRAME_MAIN_COLORS str_GPBaseFB_NCLR          /* "GPBaseFB.NCLR" */
#define FILE_FRAME_SUB_COLORS str_GPBaseFT_NCLR           /* "GPBaseFT.NCLR" */
#define FILE_FONT_COLORS str_GPBaseFont_NCLR              /* "GPBaseFont.NCLR" */
#define FILE_STAGE_COLORS str_GPBaseBTVF_NCLR             /* "GPBaseBTVF.NCLR" */
#define FILE_SET_COLORS str_GPBaseBWTVF2_NCLR             /* "GPBaseBWTVF2.NCLR" */
#define FILE_THREE_COLORS str_GPBaseBWTVF1_NCLR           /* "GPBaseBWTVF1.NCLR" */
#define FILE_OTHER_COLORS str_GPBaseBWTVF0_NCLR           /* "GPBaseBWTVF0.NCLR" */
#define FILE_FRAME_MAIN_MAP str_GPBaseFB0_NSCR            /* "GPBaseFB0.NSCR" */
#define FILE_FRAME_SUB_MAP str_GPBaseFT0_NSCR             /* "GPBaseFT0.NSCR" */
#define FILE_STAGE_MAP str_GPBaseTVF0_NSCR                /* "GPBaseTVF0.NSCR" */
#define FILE_SET_MAP str_GPBaseWTVF2_NSCR                 /* "GPBaseWTVF2.NSCR" */
#define FILE_THREE_MAP str_GPBaseWTVF1_NSCR               /* "GPBaseWTVF1.NSCR" */
#define FILE_OTHER_MAP str_GPBaseWTVF0_NSCR               /* "GPBaseWTVF0.NSCR" */
#define FILE_SCENE_CELLS str_GPBaseB_NCER                 /* "GPBaseB.NCER" */
#define FILE_SCENE_ANIMATIONS str_GPBaseB_NANR            /* "GPBaseB.NANR" */
#define FILE_TEXT_CELLS str_GPBaseT_NCER                  /* "GPBaseT.NCER" */
#define FILE_TEXT_ANIMATIONS str_GPBaseT_NANR             /* "GPBaseT.NANR" */
#define FILE_SETS_CELLS str_GPBaseTVF_NCER                /* "GPBaseTVF.NCER" */
#define FILE_SETS_ANIMATIONS str_GPBaseTVF_NANR           /* "GPBaseTVF.NANR" */
#define FILE_SPRITE_COLORS str_GPBaseOTVF_NCLR            /* "GPBaseOTVF.NCLR" */
#define DIR_SHOP str_Menu_Shop_ov020                      /* "Menu/Shop" */
#define FILE_SHELF_TILES str_ShopO_Shelf_NCGR_P_ov020     /* "ShopO_Shelf.NCGR.P": the cartridges */
#define FILE_SHELF_CELLS str_ShopO_Shelf_NCER_ov020       /* "ShopO_Shelf.NCER" */
#define FILE_SHELF_ANIMATIONS str_ShopO_Shelf_NANR_ov020  /* "ShopO_Shelf.NANR" */
#define DIR_COMMON str_Common_ov020                       /* "Common" */
#define FILE_FONT_24 str_OrderFont24_NFTR_ov020           /* "OrderFont24.NFTR" */
#define FILE_FONT_16 str_OrderFont16_NFTR_ov020           /* "OrderFont16.NFTR" */

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

static inline void SetPriority(PlayButton *button, int priority) {
  button->widget.attributes = button->widget.attributes & ~SCENE_SPRITE_PRIORITY_MASK | priority << 10;
}

static inline void SetEngine(PlayWidget *widget, short engine) {
  widget->target = engine | GRAPHICS_OBJ;
}

/* ov020 0x021DF314: the init of the play scene (vtable slot of
 * Thunk_StartPlayScene_021e4da0). Frees what an earlier run left, loads the
 * graphics of the frame, the stage picture of the mode (gPlayMode,
 * gPlayRoundRule) and the widgets, sets up the runtime and its display and
 * attaches the widget lists. In the set modes it then prepares the opening:
 * the stage pictures' keyframes and up to 24 cartridges of the set's games,
 * built-in or from the player's shelves, which fall one after another
 * (DropSetCartridge). Last come the fade in, the fonts, the stage's own setUp
 * and StartPlayOpening. */
extern "C" void InitPlayScene(MicrogamePlay *play) {
  u32 header[64]; /* a CreationHeader */

  ShutdownSceneThread(play);
  SetRomDirectory(DIR_PLAY);
  LoadObjCharFile(0x30, FILE_SPRITE_TILES, 0, 1);
  ResetBackgroundLayers(gBgLayers);
  ResetAllBackgroundLayers(gBgLayers);
  LoadCanvasCharFileWithFormat(&play->surfaces[0], FILE_FRAME_MAIN_TILES, 0, 1);
  LoadCanvasCharFileWithFormat(&play->surfaces[1], FILE_FRAME_SUB_TILES, 0, 1);
  switch (gPlayMode) {
  case PLAY_MODE_SETS:
  case PLAY_MODE_SETS_TO_BOSS:
    switch (gPlayRoundRule) {
    case 0: case 1: case 2: case 3: case 4:
      LoadCanvasCharFileWithFormat(&play->surfaces[2], FILE_STAGE_TILES, 0, 1);
      break;
    default:
      LoadCanvasCharFileWithFormat(&play->surfaces[2], FILE_SET_TILES, 0, 1);
      break;
    }
    break;
  case PLAY_MODE_THREE:
    LoadCanvasCharFileWithFormat(&play->surfaces[2], FILE_THREE_TILES, 0, 1);
    break;
  default:
    LoadCanvasCharFileWithFormat(&play->surfaces[2], FILE_OTHER_TILES, 0, 1);
    break;
  case PLAY_MODE_7: case PLAY_MODE_SLOT_8: case PLAY_MODE_SLOT_9: case PLAY_MODE_11:
    break;
  }
  LoadCanvasCharFile(&play->surfaces[3], FILE_OBJECT_TILES, 0, 1);
  LoadPaletteFile(play->resources[0], FILE_BG_COLORS, 0);
  LoadPaletteFile(play->resources[1], FILE_OBJ_COLORS, 0);
  LoadPaletteFile(play->resources[2], FILE_FRAME_MAIN_COLORS, 0);
  LoadPaletteFile(play->resources[3], FILE_FRAME_SUB_COLORS, 0);
  LoadPaletteFile(play->resources[4], FILE_FONT_COLORS, 0);
  if (gPlayMode != PLAY_MODE_7)
    LoadPaletteFile(play->resources[5], FILE_STAGE_COLORS, 0);
  /* The stage picture's colours: by stage, or by the kind of mix. */
  switch (gPlayMode) {
  case PLAY_MODE_SETS:
  case PLAY_MODE_SETS_TO_BOSS:
    switch (gPlayRoundRule) {
    case 0: case 1: case 2: case 3: case 4:
      CopyPaletteRange(play->resources[0], 0x94, play->resources[5], (gPlayRoundRule * 16 + 1) * 2, 10);
      break;
    case 5: case 14: case 18: /* shuffle */
      LoadPaletteFileToBuffer(play->resources[0], FILE_SET_COLORS, 0, 0, 0x40);
      break;
    case 6: case 15: case 19: /* ultra hard */
      LoadPaletteFileToBuffer(play->resources[0], FILE_SET_COLORS, 0, 0x40, 0x40);
      break;
    case 7: case 16: case 20: /* mirror */
      LoadPaletteFileToBuffer(play->resources[0], FILE_SET_COLORS, 0, 0x80, 0x40);
      break;
    case 8: case 17: case 21:
      LoadPaletteFileToBuffer(play->resources[0], FILE_SET_COLORS, 0, 0x80, 0x40);
      break;
    default:
      LoadPaletteFileToBuffer(play->resources[0], FILE_SET_COLORS, 0, 0, 0x40);
      break;
    }
    break;
  case PLAY_MODE_THREE:
    LoadPaletteFile(play->resources[0], FILE_THREE_COLORS, 0);
    break;
  default:
    LoadPaletteFile(play->resources[0], FILE_OTHER_COLORS, 0);
    break;
  }
  LoadScreenTilemap(play->bgResources[0], FILE_FRAME_MAIN_MAP, 0, 0);
  LoadScreenTilemap(play->bgResources[1], FILE_FRAME_SUB_MAP, 0, 0);
  AddTilemapPalette(play->bgResources[0], 12);
  AddTilemapPalette(play->bgResources[1], 12);
  switch (gPlayMode) {
  case PLAY_MODE_SETS:
  case PLAY_MODE_SETS_TO_BOSS:
    switch (gPlayRoundRule) {
    case 0: case 1: case 2: case 3: case 4:
      LoadScreenTilemap(play->bgResources[2], FILE_STAGE_MAP, 0, 0);
      break;
    default:
      LoadScreenTilemap(play->bgResources[2], FILE_SET_MAP, 0, 0);
      break;
    }
    break;
  case PLAY_MODE_THREE:
    LoadScreenTilemap(play->bgResources[2], FILE_THREE_MAP, 0, 0);
    break;
  default:
    LoadScreenTilemap(play->bgResources[2], FILE_OTHER_MAP, 0, 0);
    break;
  case PLAY_MODE_7: case PLAY_MODE_SLOT_8: case PLAY_MODE_SLOT_9: case PLAY_MODE_11:
    break;
  }
  AddTilemapPalette(play->bgResources[2], 9);
  play->sprites[PLAY_SPRITES_SCENE].files[0] =
      (void *)LoadCellBankFile(&play->sprites[PLAY_SPRITES_SCENE].cells, FILE_SCENE_CELLS, 0);
  play->sprites[PLAY_SPRITES_SCENE].files[1] =
      (void *)LoadAnimationBankFile(&play->sprites[PLAY_SPRITES_SCENE].animations, FILE_SCENE_ANIMATIONS,
                                    0);
  play->sprites[PLAY_SPRITES_TEXT].files[0] =
      (void *)LoadCellBankFile(&play->sprites[PLAY_SPRITES_TEXT].cells, FILE_TEXT_CELLS, 0);
  play->sprites[PLAY_SPRITES_TEXT].files[1] =
      (void *)LoadAnimationBankFile(&play->sprites[PLAY_SPRITES_TEXT].animations, FILE_TEXT_ANIMATIONS, 0);
  play->sprites[PLAY_SPRITES_SETS].files[0] =
      (void *)LoadCellBankFile(&play->sprites[PLAY_SPRITES_SETS].cells, FILE_SETS_CELLS, 0);
  play->sprites[PLAY_SPRITES_SETS].files[1] =
      (void *)LoadAnimationBankFile(&play->sprites[PLAY_SPRITES_SETS].animations, FILE_SETS_ANIMATIONS, 0);
  CopyPalette(&PaletteFor(0x14), 0x120, play->resources[0]);
  CopyPalette(&PaletteFor(0x24), 0x120, play->resources[0]);
  CopyPalette(&PaletteFor(0x18), 0x120, play->resources[1]);
  CopyPalette(&PaletteFor(0x28), 0x120, play->resources[1]);

  /* The runtime and its display. */
  DISPLAY(play)->setUp();
  DISPLAY(play)->unknown10 = 9;
  DISPLAY(play)->unknown14 = 9;
  DISPLAY(play)->list = &play->list2C2C;
  ResetMicrogameRuntime(&play->runtime, NextMicrogameRandomValue(&gRandom));
  SetRuntimeTempo(&play->runtime, gPlayTempo);
  switch (gPlayMode) {
  case PLAY_MODE_SETS:
  case PLAY_MODE_SETS_TO_BOSS:
    switch (gPlayRoundRule) {
    case 0:
      DISPLAY(play)->sounds[0] = 190;
      DISPLAY(play)->sounds[1] = 191;
      break;
    case 1:
      DISPLAY(play)->sounds[0] = 192;
      DISPLAY(play)->sounds[1] = 193;
      break;
    case 2:
      DISPLAY(play)->sounds[0] = 194;
      DISPLAY(play)->sounds[1] = 195;
      break;
    case 3:
      DISPLAY(play)->sounds[0] = 196;
      DISPLAY(play)->sounds[1] = 197;
      break;
    case 4:
      DISPLAY(play)->sounds[0] = 198;
      DISPLAY(play)->sounds[1] = 199;
      break;
    }
    break;
  case PLAY_MODE_SLOT_8:
    if (gSlot8KeepsSounds[gSaveManagerHigh.unknown28b54] == 0) {
      DISPLAY(play)->sounds[0] = -1;
      DISPLAY(play)->sounds[1] = -1;
    }
    break;
  }
  SetRomDirectory(DIR_PLAY);
  LoadPaletteFileForTarget(gPalettes, 0x38, FILE_SPRITE_COLORS, 0);
  SetRomDirectory(DIR_SHOP);
  LoadObjCharFile(0x30, FILE_SHELF_TILES, 0x18000, 1);
  if (gPlayMode != PLAY_MODE_7) {
    play->sprites[PLAY_SPRITES_ROUND_BUTTONS].files[0] =
        (void *)LoadCellBankFile(&play->sprites[PLAY_SPRITES_ROUND_BUTTONS].cells, FILE_SHELF_CELLS, 0);
    play->sprites[PLAY_SPRITES_ROUND_BUTTONS].files[1] =
        (void *)LoadAnimationBankFile(&play->sprites[PLAY_SPRITES_ROUND_BUTTONS].animations,
                                      FILE_SHELF_ANIMATIONS, 0);
  }

  /* The scene draws its controls in this order. */
  play->stepList.receiver = RECEIVER(play);
  AddDisplayChild(play->control, &play->stepList);
  AddDisplayChild(play->control, &play->list2C2C);
  AddDisplayChild(play->control, &play->pauseMenu);
  AddDisplayChild(play->control, &play->gameOverPanel);
  AddDisplayChild(play->control, &play->scorePanel);
  AddDisplayChild(play->control, &play->list262C);
  if (gPlayMode == PLAY_MODE_SETS || gPlayMode == PLAY_MODE_SETS_TO_BOSS)
    AddDisplayChild(play->control, &play->openingList);
  if (gPlayMode != PLAY_MODE_UNTIL_WON && gPlayMode != PLAY_MODE_11)
    AddDisplayChild(play->control, &play->pauseButton);
  AddDisplayChild(play->control, &play->fade);

  if (gPlayMode == PLAY_MODE_SETS || gPlayMode == PLAY_MODE_SETS_TO_BOSS) {
    int picture = 5; /* the animation of the stage's picture */
    switch (gPlayMode) {
    case PLAY_MODE_TEMPO_RISE:
      picture = 5;
      break;
    case PLAY_MODE_SINGLE:
    case PLAY_MODE_SETS:
    case PLAY_MODE_SETS_TO_BOSS:
      switch (gPlayRoundRule) {
      case 0: case 1: case 2: case 3: case 4:
        picture = 1;
        break;
      case 5: case 14: case 18:
        picture = 6;
        break;
      case 6: case 15: case 19:
        picture = 7;
        break;
      case 7: case 16: case 20:
        picture = 8;
        break;
      default:
        picture = 6;
        break;
      }
      break;
    case PLAY_MODE_THREE:
      picture = 4;
      break;
    }
    play->openingList.receiver = RECEIVER(play);
    SET_CONTROL_STEP(play->openingList.step, PLAY_STEP_12);
    /* The list scrolls the stage picture in; the mixed sets swing three
     * pictures past first. */
    switch (gPlayRoundRule) {
    case 0: case 1: case 2: case 3: case 4:
      PushShownMotionKeyframe(play->openingList.motion, 0, -1, 0, 384, 1);
      PushShownMotionKeyframe(play->openingList.motion, 148, -1, 0, 384, 1);
      PushShownMotionKeyframe(play->openingList.motion, 180, -1, 0, 0, 1);
      break;
    default:
      PushShownMotionKeyframe(play->openingList.motion, 0, -1, 0, 384, 1);
      PushShownMotionKeyframe(play->openingList.motion, 280, -1, 0, 384, 1);
      PushShownMotionKeyframe(play->openingList.motion, 302, -1, 0, 144, 1);
      PushShownMotionKeyframe(play->openingPictures[0].motion, 0, -1, 0, 0, 0);
      PushShownMotionKeyframe(play->openingPictures[0].motion, 190, -1, 0, 0, 1);
      PushShownMotionKeyframe(play->openingPictures[0].motion, 220, -1, 200, 0, 0);
      PushShownMotionKeyframe(play->openingPictures[0].motion, 230, picture, -200, 0, 1);
      PushShownMotionKeyframe(play->openingPictures[0].motion, 260, -1, 0, 0, 0);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 0, -1, 200, 0, 0);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 150, -1, 200, 0, 1);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 180, -1, 0, 0, 1);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 190, -1, 0, 0, 1);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 220, -1, 200, 0, 0);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 230, 10, -200, 0, 1);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 260, -1, 0, 0, 0);
      PushShownMotionKeyframe(play->openingPictures[4].motion, 280, 0, 0, 0, 0);
      break;
    }
    SetSpriteAnimParams(&play->openingPictures[1], SET_PICTURES, 0);
    play->openingPictures[1].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    SetSpriteAnimationIndex(play->openingPictures[1].image, picture);
    play->openingPictures[1].x = 128;
    play->openingPictures[1].y = -60;
    AddDisplayChild(&play->openingList, &play->openingPictures[1]);
    SetSpriteAnimParams(&play->openingPictures[0], SET_PICTURES, 0);
    play->openingPictures[0].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
    SetSpriteAnimationIndex(play->openingPictures[0].image, 1);
    play->openingPictures[0].x = 128;
    play->openingPictures[0].y = -252;
    AddDisplayChild(&play->openingList, &play->openingPictures[0]);
    switch (gPlayRoundRule) {
    case 0: case 1: case 2: case 3: case 4:
      break;
    default:
      SetSpriteAnimParams(&play->openingPictures[4], SET_PICTURES, 0);
      play->openingPictures[4].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
      SetSpriteAnimationIndex(play->openingPictures[4].image, 9);
      play->openingPictures[4].x = 128;
      play->openingPictures[4].y = -239;
      AddDisplayChild(&play->openingList, &play->openingPictures[4]);
      SetSpriteAnimParams(&play->openingPictures[3], SET_PICTURES, 0);
      play->openingPictures[3].target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
      SetSpriteAnimationIndex(play->openingPictures[3].image, 3);
      play->openingPictures[3].x = 128;
      play->openingPictures[3].y = -10;
      AddDisplayChild(&play->openingList, &play->openingPictures[3]);
      SetSpriteAnimParams(&play->openingPictures[2], SET_PICTURES, 0);
      play->openingPictures[2].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
      SetSpriteAnimationIndex(play->openingPictures[2].image, 3);
      play->openingPictures[2].x = 128;
      play->openingPictures[2].y = -202;
      AddDisplayChild(&play->openingList, &play->openingPictures[2]);
      break;
    }

    /* The cartridges of the set's games. */
    for (int half = 0; half < 2; half++) {
      for (int i = 0; i < CARTRIDGES; i++) {
        play->cartridges[half][i].widget.receiver = RECEIVER(play);
        PlayButton *button = &play->cartridges[half][i];
        SetSpriteAnimParams(button, play->sprites[PLAY_SPRITES_ROUND_BUTTONS].cells, 0, 0x300);
        play->cartridges[half][i].widget.id = i;
        SetPriority(button, 1);
        SetEngine(&play->cartridges[half][i].widget,
                  half == 0 ? GRAPHICS_SUB_ENGINE : GRAPHICS_MAIN_ENGINE);
        SetControlVisibility(&play->cartridges[half][i], 0);
        AddDisplayChild(&play->openingList, &play->cartridges[half][i]);
        play->cartridges[half][i].widget.parent = 0;
        SET_STEP(play->cartridges[0][i].widget.done, PLAY_STEP_22);
      }
    }
    play->roundButtonCount = 0;
    u16 release = 24;                 /* when the next cartridge is let go, in ticks */
    u16 landed = 48;                  /* when it is gone */
    switch (gPlaySet) {
    case 0: case 1: case 2: case 3: case 4:
      for (int slot = 0; slot < PLAY_ROUND_SET_GAMES && play->roundButtonCount < CARTRIDGES; slot++) {
        if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_BUILTIN,
                               gPlaySet * PLAY_ROUND_SET_GAMES + slot) != 0) {
          DropSetCartridge(play, &play->cartridges[0][play->roundButtonCount],
                           &play->cartridges[1][play->roundButtonCount], header, release, landed);
          release += NextMicrogameRandomValue(&gRandom) % 4 + 2 + slot / 8;
          landed = release + CARTRIDGE_FALL;
          play->roundButtonCount++;
        }
      }
      break;
    case 9: case 10: case 11: case 12: case 13:
      for (int slot = 0; slot < PLAY_ROUND_SET_GAMES && play->roundButtonCount < CARTRIDGES; slot++) {
        if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_SAVED,
                               (gPlaySet - PLAY_SET_SAVED_FIRST) * PLAY_ROUND_SET_GAMES + slot) != 0) {
          DropSetCartridge(play, &play->cartridges[0][play->roundButtonCount],
                           &play->cartridges[1][play->roundButtonCount], header, release, landed);
          release += NextMicrogameRandomValue(&gRandom) % 4 + 2 + slot / 8;
          landed = release + CARTRIDGE_FALL;
          play->roundButtonCount++;
        }
      }
      break;
    }
    /* The mixes of all built-in games, and those of the shelves too. */
    switch (gPlaySet) {
    case 5: case 6: case 7: case 8:
    case 18: case 19: case 20: case 21:
      for (int slot = 0; slot < PLAY_ROUND_BUILTIN_GAMES && play->roundButtonCount < CARTRIDGES; slot++) {
        if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_BUILTIN, slot) != 0) {
          DropSetCartridge(play, &play->cartridges[0][play->roundButtonCount],
                           &play->cartridges[1][play->roundButtonCount], header, release, landed);
          release += NextMicrogameRandomValue(&gRandom) % 4 + 2 + play->roundButtonCount / 8;
          play->roundButtonCount++;
          landed = release + CARTRIDGE_FALL;
        }
      }
      break;
    }
    switch (gPlaySet) {
    case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
      for (int slot = 0; slot < PLAY_ROUND_BUILTIN_GAMES && play->roundButtonCount < CARTRIDGES; slot++) {
        if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_SAVED, slot) != 0) {
          DropSetCartridge(play, &play->cartridges[0][play->roundButtonCount],
                           &play->cartridges[1][play->roundButtonCount], header, release, landed);
          release += NextMicrogameRandomValue(&gRandom) % 4 + 2 + play->roundButtonCount / 8;
          play->roundButtonCount++;
          landed = release + CARTRIDGE_FALL;
        }
      }
      break;
    }
  }
  play->fade.receiver = RECEIVER(play);
  play->fade.flag21 = 1;
  if (gPlayMode == PLAY_MODE_SINGLE)
    StartDisplayFade(&play->fade, 1, 1, 1, 1);
  else
    StartDisplayFade(&play->fade, 1, 16, 1, 1);
  ResetPlayRoundList(&play->rounds);
  play->rounds.scene = play;
  SetRomDirectory(DIR_COMMON);
  play->buffer41214 = LoadFile(FILE_FONT_24, 0);
  NNS_G2dFontInitAuto(play->fontLarge, play->buffer41214);
  play->buffer41220 = LoadFile(FILE_FONT_16, 0);
  NNS_G2dFontInitAuto(play->fontSmall, play->buffer41220);
  ((MicrogamePlayScene *)play)->setUp();
  StartPlayOpening(play);
  if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES) {
    AllocSoundHeaps(gSound);
    LoadSoundGroupIntoHeap(gSound, 1, 0x26);
  }
}
