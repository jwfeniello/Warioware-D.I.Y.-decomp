/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSceneView ov011_021e0464_usa_ToggleSceneView
#define SetSceneViewModeControls target_021e3190
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void SetSceneViewModeControls(u8 *, int);

extern "C" void ToggleSceneView(u8 *s, u8 *w) {
  if (s[0x150bc])
    return;
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  if (*(u8 *)(s + 0x14948)) {
    *(u8 *)(s + 0x14948) = 0;
  } else {
    *(u8 *)(s + 0x14948) = 1;
  }
  SetSceneViewModeControls(s, s[0x14948]);
}
