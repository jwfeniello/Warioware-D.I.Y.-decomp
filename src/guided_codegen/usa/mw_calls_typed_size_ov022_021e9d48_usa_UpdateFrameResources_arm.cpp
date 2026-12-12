/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021e9d48 ov022_021e9d48_usa_UpdateFrameResources
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb79c[];
}
extern "C" void UpdateFrameResources_021e9d48(u8 *scene, int time) {
  int frame = time >> 12;
  int layer, image;
  for (int i = 0; i < 10; ++i) {
    if (frame <= target_021eb79c[i].end) {
      layer = target_021eb79c[i].layer;
      image = target_021eb79c[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
