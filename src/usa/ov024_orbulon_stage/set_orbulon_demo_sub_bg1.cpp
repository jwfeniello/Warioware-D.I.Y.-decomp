#include "wwdiy/orbulon_stage.h"

extern "C" void QueueCanvasToVram(CanvasSurface *, int target, int);

// volatile: the original reads and writes the layers one after the other
#define SUB_LAYERS (*(volatile unsigned *)&gScreens[SCREEN_SUB].layers)

// Shows a picture of the broadcast (enum OrbulonDemoScreen) on sub BG1, or
// hides the layer for a negative number.
extern "C" void SetOrbulonDemoSubBg1(OrbulonStage *stage, int picture) {
  if (picture < 0) {
    SUB_LAYERS = SUB_LAYERS & ~SCREEN_LAYER_BG1;
    return;
  }
  SUB_LAYERS = SUB_LAYERS | SCREEN_LAYER_BG1;
  QueueCanvasToVram(&stage->demoImages[gOrbulonDemoImages[picture]], TARGET_SUB_BG1, 0);
  CopyWholeTilemap(&gSubBg1, 0, &stage->demoScreens[picture]);
}
