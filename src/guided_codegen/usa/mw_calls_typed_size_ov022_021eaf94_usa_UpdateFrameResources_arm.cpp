/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021eaf94 ov022_021eaf94_usa_UpdateFrameResources
#define SetAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define SetSecondarySceneFrame target_021eb1f8
#define SetPrimarySceneFrame target_021eb180
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"
extern "C" {
extern AnimationStep target_021eb6b8[];
void SetAnimationIfChanged(u8 *, int), SetControlVisibility(u8 *, int);
}
extern "C" int UpdateFrameResources_021eaf94(u8 *scene, int time) {
  int frame = time >> 12;
  int layer = 0, image = 0;
  for (int i = 0; i < 9; ++i) {
    if (frame <= target_021eb6b8[i].end) {
      layer = target_021eb6b8[i].layer;
      image = target_021eb6b8[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  if (frame <= 120) {
    SetSecondarySceneFrame(scene, image, 0, 1);
    if (frame > 0) {
      SetAnimationIfChanged(scene + 0x4369c, 14);
      SetControlVisibility(scene + 0x435d4, 1);
    }
    if (frame > 30) {
      SetAnimationIfChanged(scene + 0x4352c, 14);
      SetControlVisibility(scene + 0x43464, 1);
    }
    if (frame > 60) {
      SetAnimationIfChanged(scene + 0x433bc, 14);
      SetControlVisibility(scene + 0x432f4, 1);
    }
    if (frame > 90) {
      SetAnimationIfChanged(scene + 0x4324c, 14);
      SetControlVisibility(scene + 0x43184, 1);
    }
  } else
    SetSecondarySceneFrame(scene, image, 1, 1);
  return frame >= 240;
}
