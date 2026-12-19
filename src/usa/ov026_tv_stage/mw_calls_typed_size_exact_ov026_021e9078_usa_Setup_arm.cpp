/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_PrepareSession ov026_021e9078_usa_Setup
#define AddDisplayChild target_02010eb0
#define GetPaletteIndexForTarget target_02007eb0
#define gPalettes target_021a0a6c
#define LoadPaletteFile target_02007a58
#define gScreens target_020c94f4
#define QueueObjCharFile target_0200b0d8
#define SetRomDirectory target_0200136c
#define SetUpTvSprites target_021ec074
#define gOamSystem target_021a0b70
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void QueueObjCharFile(OamSystem *system, int target, const char *file, int offset, int compressed);
void SetRomDirectory(char *folder);
void LoadPaletteFile(PaletteBuffer *palette, char *file, int);
int GetPaletteIndexForTarget(int target);
void SetUpTvSprites(TvStage *stage);
void AddDisplayChild(PlayList *list, StageSprite *sprite);
}

/* prepareSession (slot 46): the set before the first round: the style's
 * sprite graphics and palettes (the backdrops black), the sprites at their
 * places, and all of them added to the scene's step list. */
extern "C" void TvStage_PrepareSession(TvStage *stage) {
  int i;
  PaletteBuffer *palette;

  gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_GAME;
  gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_GAME;
  gScreens[SCREEN_MAIN].bg1CharBase = 7;
  gScreens[SCREEN_SUB].bg1CharBase = 7;
  QueueObjCharFile(&gOamSystem, GRAPHICS_MAIN_ENGINE, gTvMainCharFiles[stage->style], 0, 1);
  QueueObjCharFile(&gOamSystem, GRAPHICS_SUB_ENGINE, gTvSubCharFiles[stage->style], 0, 1);
  SetRomDirectory(gTvFolder);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gTvPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gTvPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gTvMainObjPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gTvSubObjPaletteFile, 0);
  palette = &gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)];
  *palette->colors = 0;
  palette = &gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)];
  *palette->colors = 0;
  SetUpTvSprites(stage);
  AddDisplayChild(&stage->play.stepList, &stage->scoreBox);
  for (i = 0; i < TV_SCORE_DIGITS; i++)
    AddDisplayChild(&stage->play.stepList, &stage->scoreDigits[i]);
  for (i = 0; i < TV_DIALS; i++)
    AddDisplayChild(&stage->play.stepList, &stage->dials[i]);
  AddDisplayChild(&stage->play.stepList, &stage->emblem);
  for (i = 0; i < 2; i++)
    AddDisplayChild(&stage->play.stepList, &stage->speakers[i]);
  for (i = 0; i < 2; i++)
    AddDisplayChild(&stage->play.stepList, &stage->mustache[i]);
  AddDisplayChild(&stage->play.stepList, &stage->message);
  if (stage->series != TV_SERIES_NONE)
    AddDisplayChild(&stage->play.stepList, &stage->plate);
}
