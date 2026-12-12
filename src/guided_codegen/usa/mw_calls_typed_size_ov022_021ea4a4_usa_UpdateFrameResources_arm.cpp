/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021ea4a4 ov022_021ea4a4_usa_UpdateFrameResources
#define SetAnimationIfChanged target_0200aa6c
#define SetSecondarySceneFrame target_021eb1f8
#define SetControlVisibility target_0200ea20
#define SetPrimarySceneFrame target_021eb180
/* NAMES END */
struct SceneSprite {
  unsigned char prefix[0xc8];
  unsigned char animation[0xa8];
};
#include "src/guided_codegen/usa/ov022_animation_step.h"
extern "C" {
extern AnimationStep target_021eb670[];
void SetAnimationIfChanged(u8 *, int), SetControlVisibility(u8 *, int);
}
extern "C" void UpdateFrameResources_021ea4a4(u8 *scene, int time) {
  int frame = time >> 12;
  int layer, image;
  for (int i = 0; i < 6; ++i) {
    if (frame <= target_021eb670[i].end) {
      layer = target_021eb670[i].layer;
      image = target_021eb670[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  if (frame > 45) {
    SetAnimationIfChanged(
        ((SceneSprite *)(scene + 0x43184))[*(int *)(scene + 0x411f4)].animation,
        12);
    SetSecondarySceneFrame(scene, image, 0, 1);
  } else if (frame > 15) {
    SetAnimationIfChanged(
        ((SceneSprite *)(scene + 0x43184))[*(int *)(scene + 0x411f4)].animation,
        14);
    SetSecondarySceneFrame(scene, image, 0, 0);
  } else
    SetSecondarySceneFrame(scene, image, 0, 0);
}
