/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021e9ae4 ov022_021e9ae4_usa_UpdateFrameResources
#define SetFrameSpriteAnimation target_021eb0ec
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep target_021eb88c[];
extern AnimationStep target_021eb91c[];
void SetFrameSpriteAnimation(u8 *, int);
}
extern "C" void UpdateFrameResources_021e9ae4(u8 *scene, int time) {
  int frame = time >> 12;
  if (frame > 15) {
    int score = *(int *)(scene + 0x411f8);
    if (score > 999)
      score = 999;
    SetFrameSpriteAnimation(scene, score);
  }
  int layer, image;
  if (scene[0x43fe4]) {
    for (int i = 0; i < 12; ++i) {
      if (frame <= target_021eb88c[i].end) {
        layer = target_021eb88c[i].layer;
        image = target_021eb88c[i].frame;
        break;
      }
    }
  } else {
    for (int i = 0; i < 12; ++i) {
      if (frame <= target_021eb91c[i].end) {
        layer = target_021eb91c[i].layer;
        image = target_021eb91c[i].frame;
        break;
      }
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
