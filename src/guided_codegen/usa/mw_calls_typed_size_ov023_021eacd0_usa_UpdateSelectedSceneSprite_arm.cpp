/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSelectedSceneSprite ov023_021eacd0_usa_UpdateSelectedSceneSprite
#define SetAnimationIfChanged target_0200aa6c
#define InitializeSceneSpritePositions target_021ee330
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/ov023_scene_layers.h"
struct Sprite {
  u8 pad[0xc8], animation[0xa8];
};
extern "C" {
extern Step InitializeSceneSpritePositions[], target_021ee3b4[];
void ApplySceneLayerStep_021ed7c4(u8 *, int, Step *, int),
    ApplySceneLayerStep_021ed69c(u8 *, int, Step *, int), SetAnimationIfChanged(u8 *, short),
    SetControlVisibility(u8 *, int);
}
extern "C" void UpdateSelectedSceneSprite(u8 *scene,
                                                             int time) {
  int frame = time >> 12;
  ApplySceneLayerStep_021ed7c4(scene, frame, InitializeSceneSpritePositions, 11);
  ApplySceneLayerStep_021ed69c(scene, frame, target_021ee3b4, 11);
  if (frame > 67)
    SetAnimationIfChanged(
        ((Sprite *)(scene + 0x43794))[*(int *)(scene + 0x411f4)].animation, 15);
  else if (frame > 32) {
    SetAnimationIfChanged(
        ((Sprite *)(scene + 0x43794))[*(int *)(scene + 0x411f4)].animation, 14);
    SetControlVisibility(
        (u8 *)&((Sprite *)(scene + 0x43794))[*(int *)(scene + 0x411f4)], 1);
  }
  if (frame > 10) {
    *(short *)(scene + 0x44ea8) = 177;
    *(short *)(scene + 0x44eaa) = 137;
    SetAnimationIfChanged(scene + 0x44f5c, 12);
  }
}
