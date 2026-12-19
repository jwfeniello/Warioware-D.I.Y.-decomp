/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonDemoSubBg1 ov024_021ef448_usa_SelectSecondaryEntry
#define QueueCanvasToVram target_01ff87cc
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define gSubBg1 target_021a0b34
/* NAMES END */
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
  LoadTileResourceAt(&gSubBg1, 0, &stage->demoScreens[picture]);
}
