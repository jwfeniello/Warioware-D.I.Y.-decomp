/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateResult ov026_021e9afc_usa_UpdateSceneDisplayLayers
#define gScreens target_020c94f4
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define UpdateTvSignalIcon target_021ec804
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void LoadSceneBackgroundCharData(int target, const void *chars, int, int),
    LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
void UpdateTvSignalIcon(TvStage *stage);
}

/* updateResult (slot 57): the zoom of TvStage_UpdateCommand backwards, out
 * of the television, over the 10 ticks of the result. */
extern "C" void TvStage_UpdateResult(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  int frame = TV_OPEN_TICKS - (time >> 12);
  if (frame < 0)
    frame = 0;
  if (frame > TV_OPEN_MAIN_FRAMES - 1)
    gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG2;
  else {
    gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG2;
    LoadSceneBackgroundCharData(STAGE_MAIN_BG2, gTvOpenMainChars[stage->style][frame], 0, 1);
    LoadTileResourceAt(&gMainBg2, 0, &stage->openMain[frame]);
  }
  if (frame > TV_OPEN_SUB_FRAMES - 1)
    gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG2;
  else {
    gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG2;
    LoadSceneBackgroundCharData(STAGE_SUB_BG2, gTvOpenSubChars[stage->style][frame], 0, 1);
    LoadTileResourceAt(&gSubBg2, 0, &stage->openSub[frame]);
  }
}
