/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAlternateSceneMotionSequence ov025_021ec1dc_usa_SetAlternateSceneMotionSequence
#define StartWidgetMotionDefault target_0200d75c
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define gPalettes target_021a0a6c
#define LoadPaletteFromBuffer target_02007b0c
#define GetSpriteShapeSizeIndex target_02007eb0
#define UpdateAnimationTimer target_0200d814
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
#define SetAnimationIfChanged target_0200aa6c
#define LoadSceneSpriteTiles target_021ef5d0
#define PushAnimationKeyframe target_0200d7bc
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
void SetAnimationIfChanged(u8 *, int);
void LoadSceneSpriteTiles(u8 *);
}
extern "C" void SetAlternateSceneMotionSequence(u8 *scene) {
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
  SetControlVisibility(scene + 0x4348c, 1);
  SetControlVisibility(scene + 0x435fc, 1);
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
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(600), 4, 120, 125, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(3480), 4, 120, 125, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(3600), 10, 121, 121, 4);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(5280), 10, 121, 121, 4);
  PushAnimationKeyframe(scene + 0x42ef0, SCENE_MOTION_TIME(5400), 10, 121, 121, 3, 1,
                  284);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(7080), 10, 121, 184, 3);
  StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(10560), 10, 121, 184, 3);
  if (*(int *)(scene + 0x411f4)) {
    StartWidgetMotionDefault(scene + 0x42ef0, SCENE_MOTION_TIME(10680), 6, 120, 125, 0);
  }
  scene[0x42ef8] &= ~2;
  *(short *)(scene + 0x434a0) = 0;
  *(short *)(scene + 0x434a2) = 0;
  UpdateAnimationTimer(scene + 0x434b0);
  StartWidgetMotionDefault(scene + 0x434b0,
                  (unsigned short)_s32_div_f(0, gPlayTempo), -1, -32,
                  -32, 0);
  StartWidgetMotionDefault(scene + 0x434b0, SCENE_MOTION_TIME(3480), -1, -32, -32, 0);
  StartWidgetMotionDefault(scene + 0x434b0, SCENE_MOTION_TIME(3600), 0, 121, 121, 0);
  StartWidgetMotionDefault(scene + 0x434b0, SCENE_MOTION_TIME(5280), 0, 121, 121, 2);
  StartWidgetMotionDefault(scene + 0x434b0, SCENE_MOTION_TIME(5400), 0, 120, 125, 2);
  StartWidgetMotionDefault(scene + 0x434b0, SCENE_MOTION_TIME(7080), 0, 120, 188, 2);
  scene[0x434b8] &= ~2;
  *(short *)(scene + 0x43610) = 0;
  *(short *)(scene + 0x43612) = 0;
  UpdateAnimationTimer(scene + 0x43620);
  StartWidgetMotionDefault(scene + 0x43620,
                  (unsigned short)_s32_div_f(0, gPlayTempo), -1, -32,
                  -32, 0);
  StartWidgetMotionDefault(scene + 0x43620, SCENE_MOTION_TIME(3480), -1, -32, -32, 0);
  StartWidgetMotionDefault(scene + 0x43620, SCENE_MOTION_TIME(3600), 11, 121, 121, 0);
  StartWidgetMotionDefault(scene + 0x43620, SCENE_MOTION_TIME(7680), 11, 121, 121, 2);
  StartWidgetMotionDefault(scene + 0x43620, SCENE_MOTION_TIME(7800), 11, 121, 121, 2);
  StartWidgetMotionDefault(scene + 0x43620, SCENE_MOTION_TIME(8880), 11, 121, 184, 2);
  scene[0x43628] &= ~2;
  SetAnimationIfChanged(scene + 0x43104, 14);
}
