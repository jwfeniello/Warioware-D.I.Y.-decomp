#include "src/guided_codegen/usa/scene_motion_tracks.h"
extern "C" void ov025_021ed280_usa_StartSceneMotionTracks(u8 *scene) {
  target_02005b84(scene + 0x411c8, 500);
  *(short *)(scene + 0x42ee0) = 0;
  *(short *)(scene + 0x42ee2) = 0;
  target_0200d814(scene + 0x42ef0);
  target_0200d75c(scene + 0x42ef0,
                  (unsigned short)target_020b3f68(0, target_020c0b70), 4, 120,
                  125, 0);
  target_0200d75c(scene + 0x42ef0, (unsigned short)(7080 / target_020c0b70), 4,
                  120, 125, 0);
  target_0200d75c(scene + 0x42ef0, (unsigned short)(7200 / target_020c0b70), 7,
                  120, 125, 0);
  scene[0x42ef8] &= ~2;
  target_0200ea20(scene + 0x4376c, 1);
  *(short *)(scene + 0x43780) = 0;
  *(short *)(scene + 0x43782) = 0;
  target_0200d814(scene + 0x43790);
  target_0200d75c(scene + 0x43790,
                  (unsigned short)target_020b3f68(0, target_020c0b70), 15, 270,
                  130, 1);
  target_0200d75c(scene + 0x43790, (unsigned short)(7080 / target_020c0b70), 15,
                  147, 130, 1);
  target_0200d75c(scene + 0x43790, (unsigned short)(7200 / target_020c0b70), -1,
                  -32, -32, 1);
  scene[0x43798] &= ~2;
  target_0200ea20(scene + 0x438dc, 0);
  *(short *)(scene + 0x438f0) = 0;
  *(short *)(scene + 0x438f2) = 0;
  target_0200d814(scene + 0x43900);
  target_0200d75c(scene + 0x43900,
                  (unsigned short)target_020b3f68(0, target_020c0b70), -1, 336,
                  46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(2400 / target_020c0b70), 18,
                  336, 46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(3480 / target_020c0b70), 18,
                  128, 46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(27600 / target_020c0b70),
                  18, 128, 46, 1);
  target_0200d75c(scene + 0x43900, (unsigned short)(28680 / target_020c0b70),
                  18, -80, 46, 1);
  scene[0x43908] &= ~2;
  scene[0x44ffa] = 0;
}
