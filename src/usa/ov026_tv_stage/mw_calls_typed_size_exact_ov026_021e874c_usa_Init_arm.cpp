/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_SetUp ov026_021e874c_usa_Init
#define LoadScreenTilemap target_02009380
#define LoadScreenSoundGroup target_0200604c
#define gSound target_020ca010
#define sprintf target_020ab084
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define SetRomDirectory target_0200136c
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define AddDisplayChild target_02010eb0
#define gSubBg3 target_021a0b5c
#define gPlaySet target_021a2c78
#define gPlayMode target_021a2c38
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetRomDirectory(char *folder);
void sprintf(char *, const char *, ...);
void LoadScreenTilemap(BgLayer *tilemap, const char *file, int, int);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void FillCanvas(CanvasSurface *, int color);
void QueueCanvasToVram(CanvasSurface *, int target, int);
void FillTilemapRange(BgLayer *, int cell);
int LoadCellBankFile(int *bank, const char *file, int);
int LoadAnimationBankFile(int *bank, const char *file, int);
void LoadScreenSoundGroup(unsigned char *player, int soundGroup);
void AddDisplayChild(unsigned char *list, StageSprite *sprite);
extern BgLayer gSubBg3; /* sub BG3 */
extern unsigned char gSound[];
}

/* The sound groups with the stage's music, one per series. */
#define TV_SOUND_GROUP_1 0x39
#define TV_SOUND_GROUP_2 0x3a
#define TV_SOUND_GROUP_3 0x3b

/* setUp (slot 43): picks the look of the set and the series from the kind of
 * session, then loads the tilemaps, the cells and the animations of that
 * style, and the series' sounds. The shop's stages (PLAY_MODE_SETS) are by
 * gPlaySet:
 *
 *            Diamond Software   D.I.Y.        Mix All
 *   shuffle  0-5                9-14          18
 *   hard     6                  15            19
 *   mirror   7 (not used)       16 (not used) 20
 *   unused   8                  17            21 */
extern "C" void TvStage_SetUp(TvStage *stage) {
  char openMainFile[0x80];
  char openSubFile[0x80];
  int i;
  int set;

  SetRomDirectory(gTvFolder);
  stage->noIntro = 0;
  stage->isSample = 0;
  stage->showsDials = 1;
  switch (gPlayMode) {
  case PLAY_MODE_SETS:
    set = gPlaySet;
    switch (set) {
    case 6: case 15: case 19:
      stage->style = TV_STYLE_HARD; break;
    case 7: case 16: case 20:
      stage->style = TV_STYLE_MIRROR; break;
    case 8: case 17: case 21:
      stage->style = TV_STYLE_UNUSED; break;
    default:
      stage->style = TV_STYLE_SHUFFLE; break;
    }
    switch (set) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
      stage->series = TV_SERIES_DIAMOND; break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
      stage->series = TV_SERIES_DIY; break;
    case 18: case 19: case 20: case 21:
      stage->series = TV_SERIES_MIX; break;
    }
    break;
  case PLAY_MODE_THREE:
    stage->style = TV_STYLE_TEST;
    stage->noIntro = 1;
    stage->showsDials = 0;
    break;
  case PLAY_MODE_SLOT_8:
    stage->isSample = 1;
    /* fallthrough */
  case PLAY_MODE_UNTIL_WON:
  case PLAY_MODE_11:
    stage->showsDials = 0;
    /* fallthrough */
  default:
    stage->style = TV_STYLE_SINGLE;
    stage->noIntro = 1;
    break;
  }

  for (i = 0; i < TV_OPEN_MAIN_FRAMES; i++) {
    sprintf(openMainFile, gTvOpenMainFiles[i], gTvStyleCodes[stage->style]);
    LoadScreenTilemap(&stage->openMain[i], openMainFile, 0, 0);
  }
  for (i = 0; i < TV_OPEN_SUB_FRAMES; i++) {
    sprintf(openSubFile, gTvOpenSubFiles[i], gTvStyleCodes[stage->style]);
    LoadScreenTilemap(&stage->openSub[i], openSubFile, 0, 0);
  }
  for (i = 0; i < TV_PICTURES; i++) {
    LoadScreenTilemap(&stage->pictures[i], gTvPictureFiles[i], 0, 0);
  }
  InitCanvasSurface(&stage->blankTile, 1, 1);
  FillCanvas(&stage->blankTile, 0);
  LoadScreenTilemap(&stage->frameMain, gTvFrameMainFiles[stage->style], 0, 0);
  LoadScreenTilemap(&stage->frameSub, gTvFrameSubFiles[stage->style], 0, 0);
  LoadScreenTilemap(&stage->gameOverMain, gTvGameOverMainFiles[stage->style], 0, 0);
  LoadScreenTilemap(&stage->gameOverSub, gTvGameOverSubFiles[stage->style], 0, 0);
  QueueCanvasToVram(&stage->blankTile, STAGE_SUB_BG | 3, 0);
  FillTilemapRange(&gSubBg3, 0);
  stage->mainSprites.files[0] =
      (void *)LoadCellBankFile(&stage->mainSprites.cells, gTvMainCellFiles[stage->style], 0);
  stage->mainSprites.files[1] = (void *)LoadAnimationBankFile(
      &stage->mainSprites.animations, gTvMainAnimationFiles[stage->style], 0);
  stage->subSprites.files[0] =
      (void *)LoadCellBankFile(&stage->subSprites.cells, gTvSubCellFiles[stage->style], 0);
  stage->subSprites.files[1] = (void *)LoadAnimationBankFile(
      &stage->subSprites.animations, gTvSubAnimationFiles[stage->style], 0);
  switch (stage->series) {
  case TV_SERIES_DIY: LoadScreenSoundGroup(gSound, TV_SOUND_GROUP_1); break;
  case TV_SERIES_DIAMOND: LoadScreenSoundGroup(gSound, TV_SOUND_GROUP_2); break;
  case TV_SERIES_MIX: LoadScreenSoundGroup(gSound, TV_SOUND_GROUP_3); break;
  default: LoadScreenSoundGroup(gSound, TV_SOUND_GROUP_1); break;
  }
  if (gPlayMode == PLAY_MODE_7)
    AddDisplayChild(stage->play.control, &stage->signal);
}
