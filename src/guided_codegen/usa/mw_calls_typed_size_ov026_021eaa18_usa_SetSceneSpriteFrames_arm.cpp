#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec988[], target_021ec91c[], target_021ec970[],
    target_021ec9dc[], target_021eca0c[];
int target_02039dbc();
void target_02005b84(u8 *, int);
void target_021ebcac(u8 *);
}
extern "C" void ov026_021eaa18_usa_SetSceneSpriteFrames(u8 *scene) {
  if (target_02039dbc()) {
    switch (*(int *)(scene + 0x43e58)) {
    case 2:
      target_02005b84(scene + 0x411c8, 462);
      break;
    case 0:
      target_02005b84(scene + 0x411c8, 470);
      break;
    case 1:
      target_02005b84(scene + 0x411c8, 478);
      break;
    default:
      target_02005b84(scene + 0x411c8, 462);
      break;
    }
  }
  target_021ebcac(scene);
  for (int i = 0; i < *(int *)(scene + 0x411f4); i++)
    target_0200aa2c(((SceneSprite *)(scene + 0x42a34))[i].animation,
                    (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
  target_0200aa2c(scene + 0x430bc, target_021ec988[*(int *)(scene + 0x43e54)]);
  target_0200aa2c(scene + 0x4350c, target_021ec91c[*(int *)(scene + 0x43e54)]);
  target_0200aa2c(scene + 0x4367c, target_021ec970[*(int *)(scene + 0x43e54)]);
  for (int i = 0; i < 2; ++i)
    target_0200aa2c(((SceneSprite *)(scene + 0x43724))[i].animation,
                    (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 3));
  *(int *)(scene + 0x43e60) = 0;
}
