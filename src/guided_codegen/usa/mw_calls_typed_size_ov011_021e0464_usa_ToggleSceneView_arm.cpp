#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void target_021e3190(u8 *, int);

extern "C" void ov011_021e0464_usa_ToggleSceneView(u8 *s, u8 *w) {
  if (s[0x150bc])
    return;
  target_02037bd4(s, w, 0, 1, 0);
  if (*(u8 *)(s + 0x14948)) {
    *(u8 *)(s + 0x14948) = 0;
  } else {
    *(u8 *)(s + 0x14948) = 1;
  }
  target_021e3190(s, s[0x14948]);
}
