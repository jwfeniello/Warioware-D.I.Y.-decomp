/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateMenuTileExit ov002_021e6104_usa_AnimateMenuTileExit
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define StartMenuTileExitAnimation target_021e6364
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Layout {
  short id, x, y;
  u8 rest[58];
};
extern "C" {
extern Layout target_021f1d4c[];
extern short target_021f1d4e[], target_021f1d50[];
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2cc4;
void UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    StartWidgetMotion(u8 *, int, int, int, int, int, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), StartMenuTileExitAnimation(u8 *, u8 *),
    SetControlVisibility(u8 *, int);
}

extern "C" void AnimateMenuTileExit(u8 *scene) {
  scene[88] |= 128;
  scene[0x18054] = 0;
  UpdateAnimationTimer(scene + 0x17fbc);
  StartWidgetMotionDefault(scene + 0x17fbc, 0, -1, 0, 0, 0);
  StartWidgetMotion(scene + 0x17fbc, 8, -1, 0, 0, 0, 8);
  StartWidgetMotion(scene + 0x17fbc, 16, -1, 0, 0, 0, 8);
  StartWidgetMotionDefault(scene + 0x17fbc, 60, -1, 0, 0, 0);
  {
    MemberCallbackRecord cb = target_021ef7c0[141];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x1803c) = cb;
  }
  {
    MemberCallbackRecord cb = target_021ef7c0[138];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x1804c) = cb;
  }
  int selected = target_021a2cc4;
  MoveWidgetToAbsolutePositionAlt(scene + 0xcfe4, target_021f1d4c[selected].x,
                  target_021f1d4c[selected].y, 16, 1);
  for (int i = 0; i < 18; i++) {
    short x = target_021f1d4c[i].x, y = target_021f1d4c[i].y;
    MoveWidgetToAbsolutePositionAlt(scene + 0xb044 + i * 368, x, y, 16, 1);
    MoveWidgetToAbsolutePositionAlt(scene + 0xd5a4 + i * 368, x, y, 16, 1);
  }
  for (int i = 23; i < 25; i++)
    MoveWidgetToAbsolutePositionAlt(scene + 0xb044 + i * 368, target_021f1d4c[i].x,
                    target_021f1d4c[i].y, 16, 1);
  for (int i = 18; i <= 21; i++) {
    StartMenuTileExitAnimation(scene, scene + 0xb044 + i * 368);
    StartMenuTileExitAnimation(scene, scene + 0xd5a4 + i * 368);
  }
  StartMenuTileExitAnimation(scene, scene + 0xd434);
  SetControlVisibility(scene + 0xcfe4, 0);
}
