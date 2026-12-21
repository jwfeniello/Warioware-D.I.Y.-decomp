#include "wwdiy/orbulon_stage.h"

// Shows a picture (enum OrbulonMainScreen) on main BG1, the smoke in front
// of the sky; a negative number hides the layer.
extern "C" void SetOrbulonMainBg1(OrbulonStage *stage, int picture) {
  if (picture < 0) {
    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
    return;
  }
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
  LoadCharacterGraphicsMemory(TARGET_MAIN_BG1, gOrbulonCharacters[gOrbulonMainCharacters[picture]],
                              0, 1);
  CopyWholeTilemap(&gMainBg1, 0, &stage->mainScreens[picture]);
}
