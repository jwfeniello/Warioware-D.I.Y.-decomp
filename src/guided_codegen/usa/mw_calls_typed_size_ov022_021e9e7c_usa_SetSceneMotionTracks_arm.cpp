/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneMotionTracks_021e9e7c ov022_021e9e7c_usa_SetSceneMotionTracks
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define gPlayMaxLives target_021a2c44
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "src/guided_codegen/usa/scene_motion_tracks.h"
struct Sprite {
  u8 pad[20];
  short x, y;
  u8 pad2[0xb0];
  u8 animation[0xa8];
};
extern "C" {
extern int gPlayMaxLives;
void SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void SetSceneMotionTracks_021e9e7c(u8 *scene) {
  for (int i = 0; i < 4; ++i) {
    SetControlVisibility(scene + 0x43184 + i * 368, (i < gPlayMaxLives));
  }
  SetSpriteAnimationIndex(
      ((Sprite *)(scene + 0x43184))[*(int *)(scene + 0x411f4)].animation, 0);
  int index = *(int *)(scene + 0x411f4);
  ((Sprite *)(scene + 0x43184))[index].x = index * 43 + 64;
  ((Sprite *)(scene + 0x43184))[index].y = 120;
  *(short *)(scene + 0x43d18) = 0;
  *(short *)(scene + 0x43d1a) = 0;
  UpdateAnimationTimer(scene + 0x43d28);
  StartWidgetMotionDefault(scene + 0x43d28,
                  (unsigned short)(_s32_div_f(0, gPlayTempo)), 17,
                  -128, -64, 0);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(1680), 17, -128, -64, 0);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(1800), 17, 128, 52, 4);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(2400), 17, 128, -64, 4);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(5400), 17, 128, -64, 2);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(6240), 17, 128, 56, 2);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(7080), 17, 128, 56, 2);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(7200), 17, 128, 52, 2);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(10800), 17, 128, 52, 0);
  StartWidgetMotionDefault(scene + 0x43d28, SCENE_MOTION_TIME(14400), 17, -128, -64, 0);
  scene[0x43d30] = (scene[0x43d30] & ~2);
  SetControlVisibility(scene + 0x43d04, 1);
  *(short *)(scene + 0x43e88) = 0;
  *(short *)(scene + 0x43e8a) = 0;
  UpdateAnimationTimer(scene + 0x43e98);
  StartWidgetMotionDefault(scene + 0x43e98,
                  (unsigned short)(_s32_div_f(0, gPlayTempo)), 2, 360,
                  80, 1);
  StartWidgetMotionDefault(scene + 0x43e98, SCENE_MOTION_TIME(1800), 2, 128, 80, 1);
  StartWidgetMotionDefault(scene + 0x43e98, SCENE_MOTION_TIME(10920), 2, 128, 80, 1);
  StartWidgetMotionDefault(scene + 0x43e98, SCENE_MOTION_TIME(12600), 2, -104, 80, 1);
  scene[0x43ea0] = (scene[0x43ea0] & ~2);
  SetControlVisibility(scene + 0x43e74, 1);
}
