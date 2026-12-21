#include "wwdiy/tv_stage.h"

extern "C" void LoadCharacterGraphicsMemory(int target, const void *chars, int, int),
    CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);

/* Shows a picture on the television: main BG1, behind the set (BG2). */
extern "C" void SetTvPicture(TvStage *stage, int picture) {
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 1) = 1;
  LoadCharacterGraphicsMemory(STAGE_MAIN_BG1, gTvPictureChars[gTvPictureCharIndex[picture]], 0, 1);
  CopyWholeTilemap(&gMainBg1, 0, &stage->pictures[picture]);
}
