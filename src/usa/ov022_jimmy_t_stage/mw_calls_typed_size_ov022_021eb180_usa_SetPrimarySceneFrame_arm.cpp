/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_ShowBottomFrame ov022_021eb180_usa_SetPrimarySceneFrame
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern int gJimmyTFrameChars[];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(BgLayer *, int, Tilemap *);
}

/* Shows stage frame `frame` (enum JimmyTFrame) on the bottom screen, or
 * hides the picture if it is negative. */
extern "C" void JimmyTStage_ShowBottomFrame(JimmyTStage *stage, int frame) {
  if (frame < 0) {
    gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG2;
    return;
  }
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG2;
  LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gJimmyTFrameChars[frame], 0, 1);
  LoadTileResourceAt(&gMainBg2, 0, &stage->frameTilemaps[frame]);
}
