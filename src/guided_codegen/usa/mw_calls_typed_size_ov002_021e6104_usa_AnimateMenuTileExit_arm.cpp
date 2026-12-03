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
void target_0200d814(u8 *), target_0200d75c(u8 *, int, int, int, int, int),
    target_0200d78c(u8 *, int, int, int, int, int, int),
    target_0200f084(u8 *, int, int, int, int), target_021e6364(u8 *, u8 *),
    target_0200ea20(u8 *, int);
}

extern "C" void ov002_021e6104_usa_AnimateMenuTileExit(u8 *scene) {
  scene[88] |= 128;
  scene[0x18054] = 0;
  target_0200d814(scene + 0x17fbc);
  target_0200d75c(scene + 0x17fbc, 0, -1, 0, 0, 0);
  target_0200d78c(scene + 0x17fbc, 8, -1, 0, 0, 0, 8);
  target_0200d78c(scene + 0x17fbc, 16, -1, 0, 0, 0, 8);
  target_0200d75c(scene + 0x17fbc, 60, -1, 0, 0, 0);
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
  target_0200f084(scene + 0xcfe4, target_021f1d4c[selected].x,
                  target_021f1d4c[selected].y, 16, 1);
  for (int i = 0; i < 18; i++) {
    short x = target_021f1d4c[i].x, y = target_021f1d4c[i].y;
    target_0200f084(scene + 0xb044 + i * 368, x, y, 16, 1);
    target_0200f084(scene + 0xd5a4 + i * 368, x, y, 16, 1);
  }
  for (int i = 23; i < 25; i++)
    target_0200f084(scene + 0xb044 + i * 368, target_021f1d4c[i].x,
                    target_021f1d4c[i].y, 16, 1);
  for (int i = 18; i <= 21; i++) {
    target_021e6364(scene, scene + 0xb044 + i * 368);
    target_021e6364(scene, scene + 0xd5a4 + i * 368);
  }
  target_021e6364(scene, scene + 0xd434);
  target_0200ea20(scene + 0xcfe4, 0);
}
