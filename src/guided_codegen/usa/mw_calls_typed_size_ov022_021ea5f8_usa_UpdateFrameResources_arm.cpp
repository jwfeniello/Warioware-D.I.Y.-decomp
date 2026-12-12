/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021ea5f8 ov022_021ea5f8_usa_UpdateFrameResources
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb610[];
}
extern "C" void UpdateFrameResources_021ea5f8(u8 *scene, int time) {
  int frame = time >> 12;
  frame %= 30;
  int layer, image; /* The final entry covers the rest of the 30-frame cycle. */
  for (int i = 0; i < 4; ++i) {
    if (frame <= target_021eb610[i].end) {
      layer = target_021eb610[i].layer;
      image = target_021eb610[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
