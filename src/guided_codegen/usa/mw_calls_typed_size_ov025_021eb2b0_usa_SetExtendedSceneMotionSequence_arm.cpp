/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetExtendedSceneMotionSequence ov025_021eb2b0_usa_SetExtendedSceneMotionSequence
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define PushAnimationKeyframe target_0200d7bc
#define gPalettes target_021a0a6c
#define LoadPaletteFromBuffer target_02007b0c
#define GetSpriteShapeSizeIndex target_02007eb0
#define UpdateAnimationTimer target_0200d814
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
#define LoadSceneSpriteTiles target_021ef5d0
/* NAMES END */
#include "src/guided_codegen/usa/scene_motion_tracks.h"
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x1c];
  int mainMode;
  u8 p3[0x34];
  int mainPriority1, mainPriority2;
  u8 p4[0xc8];
  unsigned secondary;
  u8 p5[0x1c];
  int subMode;
  u8 p6[0x34];
  int subPriority1, subPriority2;
};
extern "C" {
extern Display gScreens;
extern u8 gPalettes[], target_021f098c[];
void LoadPaletteFromBuffer(u8 *, u8 *, int);
int GetSpriteShapeSizeIndex(int);
void LoadSceneSpriteTiles(u8 *);
}
extern "C" void SetExtendedSceneMotionSequence(u8 *scene) {
  gScreens.primary |= 2;
  gScreens.secondary |= 2;
  LoadPaletteFromBuffer(gPalettes + 12 * GetSpriteShapeSizeIndex(20), target_021f098c,
                  0);
  LoadPaletteFromBuffer(gPalettes + 12 * GetSpriteShapeSizeIndex(36), target_021f098c,
                  0);
  gScreens.mainMode = 7;
  gScreens.subMode = 7;
  gScreens.mainPriority1 = 1;
  gScreens.mainPriority2 = 1;
  gScreens.subPriority1 = 1;
  gScreens.subPriority2 = 1;
  LoadSceneSpriteTiles(scene);
  SetControlVisibility(scene + 0x42d5c, 1);
  SetControlVisibility(scene + 0x43a4c, 1);
  SetControlVisibility(scene + 0x43bbc, 1);
  SetControlVisibility(scene + 0x42ecc, 1);
  SetControlVisibility(scene + 0x4303c, 1);
  SetControlVisibility(scene + 0x431ac, 0);
  SetControlVisibility(scene + 0x4331c, 0);
  SetControlVisibility(scene + 0x4348c, 0);
  SetControlVisibility(scene + 0x435fc, 0);
  for (int i = 0; i < 3; ++i) {
    SetControlVisibility(scene + 0x4290c + i * 368, 1);
  }
  *(short *)(scene + 0x42ee0) = 0;
  *(short *)(scene + 0x42ee2) = 0;
  UpdateAnimationTimer(scene + 0x42ef0);
  StartWidgetMotionDefault(scene + 0x42ef0,
                  (unsigned short)_s32_div_f(0, gPlayTempo), 3, 118,
                  86, 2);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(480), 3, 118, 123, 2);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(600), 9, 118, 123, 4);
  PushAnimationKeyframe(scene + 0x42ef0, SCENE_MOTION_TIME(1200), 9, 118, 123, 4, 1,
                  279);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(1680), 9, 118, 86, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(2400), 9, 118, 86, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(2880), 9, 118, 123, 2);
  PushAnimationKeyframe(scene + 0x42ef0, SCENE_MOTION_TIME(4800), 9, 118, 123, 4, 1,
                  279);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(5280), 9, 118, 86, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(6000), 9, 118, 86, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(6480), 9, 118, 123, 2);
  PushAnimationKeyframe(scene + 0x42ef0, SCENE_MOTION_TIME(8400), 9, 118, 123, 4, 1,
                  279);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(8880), 9, 118, 86, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(9600), 9, 118, 86, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(10080), 9, 118, 123, 2);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(11040), 4, 120, 125, 2);
  scene[0x42ef8] &= ~2;
  *(short *)(scene + 0x431c0) = 0;
  *(short *)(scene + 0x431c2) = 0;
  UpdateAnimationTimer(scene + 0x431d0);
  StartWidgetMotionDefault(scene + 0x431d0,
                  (unsigned short)_s32_div_f(0, gPlayTempo), -1, -24,
                  -24, 0);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(1440), -1, -24, -24, 0);
  PushAnimationKeyframe(scene + 0x431d0, SCENE_MOTION_TIME(1560), 12, 124, 48, 4, 1,
                  282);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(2640), 12, 124, -48, 4);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(2880), 12, 124, -48, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(3120), 12, 124, -16, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(3240), 12, -24, -24, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(5040), 12, -24, -24, 2);
  PushAnimationKeyframe(scene + 0x431d0, SCENE_MOTION_TIME(5160), 12, 124, 48, 4, 1,
                  282);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(6240), 12, 124, -48, 4);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(6480), 12, 124, -48, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(6720), 12, 124, -16, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(6840), 12, -24, -24, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(8640), 12, -24, -24, 2);
  PushAnimationKeyframe(scene + 0x431d0, SCENE_MOTION_TIME(8760), 12, 124, 48, 4, 1,
                  282);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(9840), 12, 124, -48, 4);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(10080), 12, 124, -48, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(10320), 12, 124, -16, 2);
  StartWidgetMotionDefault(scene + 0x431d0, SCENE_MOTION_TIME(10440), 12, -24, -24, 2);
  scene[0x431d8] &= ~2;
  *(short *)(scene + 0x43330) = 0;
  *(short *)(scene + 0x43332) = 0;
  UpdateAnimationTimer(scene + 0x43340);
  StartWidgetMotionDefault(scene + 0x43340,
                  (unsigned short)_s32_div_f(0, gPlayTempo), -1, -24,
                  -24, 0);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(1440), -1, -24, -24, 0);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(1560), 0, 124, 240, 4);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(2640), 0, 124, 144, 4);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(2880), 0, 124, 144, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(3120), 0, 124, 176, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(3240), 0, -24, -24, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(5040), 0, -24, -24, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(5160), 0, 124, 240, 4);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(6240), 0, 124, 144, 4);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(6480), 0, 124, 144, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(6720), 0, 124, 176, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(6840), 0, -24, -24, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(8640), 0, -24, -24, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(8760), 0, 124, 240, 4);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(9840), 0, 124, 144, 4);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(10080), 0, 124, 144, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(10320), 0, 124, 176, 2);
  StartWidgetMotionDefault(scene + 0x43340, SCENE_MOTION_TIME(10440), 0, -24, -24, 2);
  scene[0x43348] &= ~2;
  scene[0x44ff9] = 0;
}
