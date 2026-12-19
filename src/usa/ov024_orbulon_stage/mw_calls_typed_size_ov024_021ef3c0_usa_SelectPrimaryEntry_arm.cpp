/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonDemoMainBg1 ov024_021ef3c0_usa_SelectPrimaryEntry
#define QueueCanvasToVram target_01ff87cc
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
/* NAMES END */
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
  LoadTileResourceAt(&gMainBg1, 0, &stage->demoScreens[picture]);
}
