#include "wwdiy/orbulon_stage.h"

// Shows a picture (enum OrbulonSubScreen) on sub BG1, the smoke in front of
// the sky; a negative number hides the layer.
extern "C" void SetOrbulonSubBg1(OrbulonStage *stage, int picture) {
  if (picture < 0) {
    gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    return;
  }
  gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
  LoadCharacterGraphicsMemory(TARGET_SUB_BG1, gOrbulonCharacters[gOrbulonSubCharacters[picture]],
                              0, 1);
  CopyWholeTilemap(&gSubBg1, 0, &stage->subScreens[picture]);
}
