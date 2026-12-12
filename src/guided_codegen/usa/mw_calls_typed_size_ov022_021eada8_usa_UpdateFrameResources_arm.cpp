/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021eada8 ov022_021eada8_usa_UpdateFrameResources
#define ApplySpriteIfEnabled target_02005b84
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"
extern "C" {
extern AnimationStep target_021eb58c[];
void ApplySpriteIfEnabled(u8 *, int);
}
extern "C" void UpdateFrameResources_021eada8(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame == 1)
    ApplySpriteIfEnabled(scene + 0x411c8, 0x1bb);
  int layer, image; /* The final entry covers the rest of the 30-frame cycle. */
  for (register int i = 0; i < 2; ++i) {
    if (frame % 30 < target_021eb58c[i].end) {
      layer = target_021eb58c[i].layer;
      image = target_021eb58c[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
