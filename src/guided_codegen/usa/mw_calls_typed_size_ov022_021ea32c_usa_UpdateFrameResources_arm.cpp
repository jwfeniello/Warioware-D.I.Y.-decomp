/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021ea32c ov022_021ea32c_usa_UpdateFrameResources
#define PlaySoundEffect1C2 target_021eb814
#define SetControlVisibility target_0200ea20
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep PlaySoundEffect1C2[];
void SetControlVisibility(u8 *, int);
}
extern "C" void UpdateFrameResources_021ea32c(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame > 20) {
    for (int j = 0; j < 4; ++j)
      SetControlVisibility(scene + 0x43744 + j * 0x170, 1);
  }
  int layer, image;
  for (int i = 0; i < 10; ++i) {
    if (frame <= PlaySoundEffect1C2[i].end) {
      layer = PlaySoundEffect1C2[i].layer;
      image = PlaySoundEffect1C2[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
  if (frame >= 90 && image != 89 && image != 90)
    SetControlVisibility(scene + 0x43d04, 0);
}
