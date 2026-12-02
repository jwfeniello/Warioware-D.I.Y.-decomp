#include "src/guided_codegen/usa/ov023_scene_layers.h"
struct Sprite {
  u8 pad[0xc8], animation[0xa8];
};
extern "C" {
extern Step target_021ee330[], target_021ee3b4[];
void target_021ed7c4(u8 *, int, Step *, int),
    target_021ed69c(u8 *, int, Step *, int), target_0200aa6c(u8 *, short),
    target_0200ea20(u8 *, int);
}
extern "C" void ov023_021eacd0_usa_UpdateSelectedSceneSprite(u8 *scene,
                                                             int time) {
  int frame = time >> 12;
  target_021ed7c4(scene, frame, target_021ee330, 11);
  target_021ed69c(scene, frame, target_021ee3b4, 11);
  if (frame > 67)
    target_0200aa6c(
        ((Sprite *)(scene + 0x43794))[*(int *)(scene + 0x411f4)].animation, 15);
  else if (frame > 32) {
    target_0200aa6c(
        ((Sprite *)(scene + 0x43794))[*(int *)(scene + 0x411f4)].animation, 14);
    target_0200ea20(
        (u8 *)&((Sprite *)(scene + 0x43794))[*(int *)(scene + 0x411f4)], 1);
  }
  if (frame > 10) {
    *(short *)(scene + 0x44ea8) = 177;
    *(short *)(scene + 0x44eaa) = 137;
    target_0200aa6c(scene + 0x44f5c, 12);
  }
}
