#include "wwdiy/nine_volt_stage.h"

extern "C" void LoadCharacterGraphicsMemory(int target, const void *chars, int, int),
    CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);

/* updateCommand (slot 51): the zoom into the "?" block, a picture per tick
 * on both screens; the microgame shows through the growing hole. The street
 * layer (BG1) is off. */
extern "C" void NineVoltStage_UpdateCommand(NineVoltStage *stage, int time) {
  if (time < 0 || time > NINE_VOLT_OPEN_FRAMES << 12)
    return;
  int frame = time >> 12;
  if (frame >= NINE_VOLT_OPEN_FRAMES)
    frame = NINE_VOLT_OPEN_FRAMES - 1;
  LoadCharacterGraphicsMemory(STAGE_MAIN_BG2, gNineVoltOpenMainChars[frame], 0, 1);
  if (stage->bossSky)
    CopyWholeTilemap(&gMainBg2, 0, &stage->bossOpenMain[frame]);
  else
    CopyWholeTilemap(&gMainBg2, 0, &stage->openMain[frame]);
  LoadCharacterGraphicsMemory(STAGE_SUB_BG2, gNineVoltOpenSubChars[frame], 0, 1);
  if (stage->bossSky)
    CopyWholeTilemap(&gSubBg2, 0, &stage->bossOpenSub[frame]);
  else
    CopyWholeTilemap(&gSubBg2, 0, &stage->openSub[frame]);
  gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
  gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG1;
}
