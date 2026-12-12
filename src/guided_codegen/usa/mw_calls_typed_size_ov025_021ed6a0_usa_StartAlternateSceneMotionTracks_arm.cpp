/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartAlternateSceneMotionTracks ov025_021ed6a0_usa_StartAlternateSceneMotionTracks
#define StartWidgetMotionDefault target_0200d75c
#define gPlayTempo target_020c0b70
#define UpdateAnimationTimer target_0200d814
#define _s32_div_f target_020b3f68
#define PlaySoundIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/scene_motion_tracks.h"
extern "C" void StartAlternateSceneMotionTracks(u8 *scene) {
  scene[0x44fe0] = 1;
  PlaySoundIfEnabled(scene + 0x411c8, 501);
  *(short *)(scene + 0x42ee0) = 0;
  *(short *)(scene + 0x42ee2) = 0;
  UpdateAnimationTimer(scene + 0x42ef0);
  StartWidgetMotionDefault(scene + 0x42ef0,
                  (unsigned short)_s32_div_f(0, gPlayTempo), 4, 120,
                  125, 0);
  scene[0x42ef8] &= ~2;
  SetControlVisibility(scene + 0x438dc, 0);
  *(short *)(scene + 0x438f0) = 0;
  *(short *)(scene + 0x438f2) = 0;
  UpdateAnimationTimer(scene + 0x43900);
  StartWidgetMotionDefault(scene + 0x43900,
                  (unsigned short)_s32_div_f(0, gPlayTempo), -1, 336,
                  46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(2400 / gPlayTempo), 20,
                  336, 46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(3480 / gPlayTempo), 20,
                  128, 46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(27600 / gPlayTempo),
                  20, 128, 46, 1);
  StartWidgetMotionDefault(scene + 0x43900, (unsigned short)(28680 / gPlayTempo),
                  20, -96, 46, 1);
  scene[0x43908] &= ~2;
}
