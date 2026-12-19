/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateCommand ov026_021e97a4_usa_UpdateStageBackgroundFrames
#define SetControlVisibility target_0200ea20
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define UpdateTvSignalIcon target_021ec804
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void LoadSceneBackgroundCharData(int target, const void *chars, int, int),
    LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
void UpdateTvSignalIcon(TvStage *stage);
void SetControlVisibility(StageSprite *sprite, int visible);
}

/* updateCommand (slot 51): the zoom into the television, a picture per tick:
 * 7 on the bottom screen and 9 on the top one, through whose growing hole the
 * microgame shows; then the stage's layer is off. The sprites and the picture
 * layer (BG1) are hidden, as the pictures of the zoom contain them. */
extern "C" void TvStage_UpdateCommand(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  if (time < 0)
    return;
  int frame = (time >> 12) - 1;
  if (frame < 0)
    frame = 0;
  if (frame <= TV_OPEN_MAIN_FRAMES - 1) {
    LoadSceneBackgroundCharData(STAGE_MAIN_BG2, gTvOpenMainChars[stage->style][frame], 0, 1);
    LoadTileResourceAt(&gMainBg2, 0, &stage->openMain[frame]);
  } else {
    gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG2;
  }
  if (frame <= TV_OPEN_SUB_FRAMES - 1) {
    LoadSceneBackgroundCharData(STAGE_SUB_BG2, gTvOpenSubChars[stage->style][frame], 0, 1);
    LoadTileResourceAt(&gSubBg2, 0, &stage->openSub[frame]);
  } else {
    gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG2;
  }
  gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
  for (int i = 0; i < TV_SCORE_DIGITS; ++i)
    SetControlVisibility(&stage->scoreDigits[i], 0);
  for (int i = 0; i < TV_DIALS; ++i)
    SetControlVisibility(&stage->dials[i], 0);
  SetControlVisibility(&stage->emblem, 0);
  SetControlVisibility(&stage->scoreBox, 0);
  if (stage->series != TV_SERIES_NONE)
    SetControlVisibility(&stage->plate, 0);
  for (int i = 0; i < 2; ++i)
    SetControlVisibility(&stage->mustache[i], 0);
  for (int i = 0; i < 2; ++i)
    SetControlVisibility(&stage->speakers[i], 0);
}
