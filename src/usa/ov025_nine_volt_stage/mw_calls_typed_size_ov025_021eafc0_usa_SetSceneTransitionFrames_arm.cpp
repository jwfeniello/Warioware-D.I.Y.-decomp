/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateCommand ov025_021eafc0_usa_SetSceneTransitionFrames
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" void LoadSceneBackgroundCharData(int target, const void *chars, int, int),
    LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);

/* updateCommand (slot 51): the zoom into the "?" block, a picture per tick
 * on both screens; the microgame shows through the growing hole. The street
 * layer (BG1) is off. */
extern "C" void NineVoltStage_UpdateCommand(NineVoltStage *stage, int time) {
  if (time < 0 || time > NINE_VOLT_OPEN_FRAMES << 12)
    return;
  int frame = time >> 12;
  if (frame >= NINE_VOLT_OPEN_FRAMES)
    frame = NINE_VOLT_OPEN_FRAMES - 1;
  LoadSceneBackgroundCharData(STAGE_MAIN_BG2, gNineVoltOpenMainChars[frame], 0, 1);
  if (stage->bossSky)
    LoadTileResourceAt(&gMainBg2, 0, &stage->bossOpenMain[frame]);
  else
    LoadTileResourceAt(&gMainBg2, 0, &stage->openMain[frame]);
  LoadSceneBackgroundCharData(STAGE_SUB_BG2, gNineVoltOpenSubChars[frame], 0, 1);
  if (stage->bossSky)
    LoadTileResourceAt(&gSubBg2, 0, &stage->bossOpenSub[frame]);
  else
    LoadTileResourceAt(&gSubBg2, 0, &stage->openSub[frame]);
  gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
  gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG1;
}
