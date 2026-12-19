/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTvSet ov026_021ebcac_usa_ShowSceneActorsAndBackgrounds
#define SetControlVisibility target_0200ea20
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaceTvScoreDigits target_021eb9d0
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible),
    SetSpriteAnimationIndex(SpriteImage *image, int animation), PlaceTvScoreDigits(TvStage *stage),
    LoadSceneBackgroundCharData(int target, const void *chars, int, int),
    LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
}

/* Shows the whole set on both screens: every sprite but the dials, the score
 * (or "Sample") and the two backgrounds. */
extern "C" void ShowTvSet(TvStage *stage) {
  int i;

  STAGE_BG_PRIORITY(SCREEN_SUB, 2) = 1;
  SetControlVisibility(&stage->emblem, 1);
  i = 0;
  do {
    SetControlVisibility(&stage->mustache[i], 1);
    SetControlVisibility(&stage->speakers[i], 1);
    i += 1;
  } while (i < 2);
  SetControlVisibility(&stage->scoreBox, 1);
  if (stage->series != TV_SERIES_NONE) {
    SetControlVisibility(&stage->plate, 1);
  }
  if (stage->isSample != 0) {
    SetControlVisibility(&stage->scoreDigits[0], 1);
    SetControlVisibility(&stage->scoreDigits[1], 0);
    SetControlVisibility(&stage->scoreDigits[2], 0);
    short y = gTvScoreY[stage->style];
    stage->scoreDigits[0].x = 128;
    stage->scoreDigits[0].y = y;
    SetSpriteAnimationIndex(stage->scoreDigits[0].image, TV_SCORE_SAMPLE);
  } else {
    PlaceTvScoreDigits(stage);
  }
  LoadSceneBackgroundCharData(STAGE_MAIN_BG2, gTvFrameMainChars[stage->style], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->frameMain);
  LoadSceneBackgroundCharData(STAGE_SUB_BG2, gTvFrameSubChars[stage->style], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->frameSub);
}
