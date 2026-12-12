/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpSceneMotion ov025_021ee514_usa_SetUpSceneMotion
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define _s32_div_f target_020b3f68
#define ApplySpriteIfEnabled target_02005b84
/* NAMES END */
#include "src/guided_codegen/usa/scene_motion_tracks.h"
extern "C" void SetUpSceneMotion(u8 *scene) {
  SetControlVisibility(scene + 0x2704, 1);
  SetControlVisibility(scene + 0x438dc, 0);
  *(short *)(scene + 0x438f0) = 0;
  *(short *)(scene + 0x438f2) = 0;
  UpdateAnimationTimer(scene + 0x43900);
  StartWidgetMotionDefault(scene + 0x43900,
                  (unsigned short)_s32_div_f(0, target_020c0b70), -1, 336,
                  46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(2400 / target_020c0b70), 21,
                  336, 46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(3480 / target_020c0b70), 21,
                  128, 46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(27600 / target_020c0b70),
                  21, 128, 46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(28680 / target_020c0b70),
                  21, -80, 46, 1);
  scene[0x43908] &= ~2;
  scene[0x44fe2] = 0;
  ApplySpriteIfEnabled(scene + 0x411c8, 0x1f2);
}
