/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021ea404 ov022_021ea404_usa_UpdateFrameResources
#define SetControlVisibility target_0200ea20
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb9ac[];
void SetControlVisibility(u8 *, int);
}
extern "C" void UpdateFrameResources_021ea404(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame > 38)
    SetControlVisibility(scene + 0x43184 + *(int *)(scene + 0x411f4) * 0x170, 0);
  int layer, image;
  for (int i = 0; i < 13; ++i) {
    if (frame <= target_021eb9ac[i].end) {
      layer = target_021eb9ac[i].layer;
      image = target_021eb9ac[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
