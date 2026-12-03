#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern int target_021a2c88;
void target_01ff8398(u8 *, int), target_021f3434(u8 *);
int target_021f5de8(u8 *);
}

extern "C" void ov017_021e9b2c_usa_FillGraphicsEditorLayer(u8 *scene,
                                                           u8 *button) {
  if (!target_021f4ea4(scene)) {
    u8 *audio = (u8 *)&target_0219f040;
    target_0208dd2c(*(u8 **)audio, 2);
    target_0208dea0(6, *(u8 **)audio);
    target_02037bd4(scene, button, 0, 1, 0);
    if (!target_021f5f7c(scene)) {
      target_02037cf8(scene, button, 0, 0);
      target_021f1dd4(scene);
      target_021f4ea4(scene);
      *(int *)(scene + 0x1cd94) = 0;
      target_021f1a80(scene);
      target_01ff8398(scene + 0x1ce40 + target_021a2c88 * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      target_021f5de8(scene));
      target_021f3434(scene);
    }
  }
}
