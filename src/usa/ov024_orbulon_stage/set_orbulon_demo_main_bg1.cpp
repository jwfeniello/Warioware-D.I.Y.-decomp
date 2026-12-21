#include "wwdiy/orbulon_stage.h"

extern "C" void QueueCanvasToVram(CanvasSurface *, int target, int);

// Shows a picture of the broadcast (enum OrbulonDemoScreen) on main BG1, or
// hides the layer for a negative number.
extern "C" void SetOrbulonDemoMainBg1(OrbulonStage *stage, int picture) {
  if (picture < 0) {
    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
    return;
  }
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
  QueueCanvasToVram(&stage->demoImages[gOrbulonDemoImages[picture]], TARGET_MAIN_BG1, 0);
  CopyWholeTilemap(&gMainBg1, 0, &stage->demoScreens[picture]);
}
