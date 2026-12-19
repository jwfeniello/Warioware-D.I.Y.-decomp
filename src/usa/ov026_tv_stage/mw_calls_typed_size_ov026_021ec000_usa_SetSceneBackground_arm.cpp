/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTvPicture ov026_021ec000_usa_SetSceneBackground
#define LoadCharacterGraphicsMemory target_02008a28
#define CopyWholeTilemap target_02008fac
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
/* NAMES END */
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
