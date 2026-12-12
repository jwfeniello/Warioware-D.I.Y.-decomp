/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021e9cbc ov022_021e9cbc_usa_UpdateFrameResources
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"
extern "C" {
extern AnimationStep target_021eb5a4[];
}
extern "C" void UpdateFrameResources_021e9cbc(u8 *scene, int time) {
  int frame = time >> 12;
  frame -= 10;
  int layer, image; /* The final entry covers the rest of the 30-frame cycle. */
  for (register int i = 0; i < 3; ++i) {
    if (frame % 30 <= target_021eb5a4[i].end) {
      layer = target_021eb5a4[i].layer;
      image = target_021eb5a4[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
