#include "src/guided_codegen/usa/scene_motion_tracks.h"
extern "C" void ov025_021ee514_usa_SetUpSceneMotion(u8 *scene) {
  target_0200ea20(scene + 0x2704, 1);
  target_0200ea20(scene + 0x438dc, 0);
  *(short *)(scene + 0x438f0) = 0;
  *(short *)(scene + 0x438f2) = 0;
  target_0200d814(scene + 0x43900);
  target_0200d75c(scene + 0x43900,
                  (unsigned short)target_020b3f68(0, target_020c0b70), -1, 336,
                  46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(2400 / target_020c0b70), 21,
                  336, 46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(3480 / target_020c0b70), 21,
                  128, 46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(27600 / target_020c0b70),
                  21, 128, 46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(28680 / target_020c0b70),
                  21, -80, 46, 1);
  scene[0x43908] &= ~2;
  scene[0x44fe2] = 0;
  target_02005b84(scene + 0x411c8, 0x1f2);
}
