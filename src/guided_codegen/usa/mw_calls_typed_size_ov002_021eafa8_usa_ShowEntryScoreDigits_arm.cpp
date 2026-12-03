#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Slots {
  int slot[3];
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern Slots target_021ed2ac;
extern int target_021a2c60, target_021a2cc4;
extern u8 target_021a2d24[];
void target_0200ea20(u8 *, int), target_021e65f4(u8 *, u8 *, int),
    target_021eaaec(int *, int, int), target_021eb0c8(u8 *, u8 *, int, int);
}

extern "C" void ov002_021eafa8_usa_ShowEntryScoreDigits(u8 *scene, int show) {
  *(MemberCallbackRecord *)(scene + 0x1620c) = target_020bfc00;
  if (!target_021a2c60) {
    target_0200ea20(scene + 0x161b0, 1);
    target_021e65f4(scene, scene + 0x161b0, show);
  }
  if (show) {
    u8 *save = (u8 *)target_021a2d24;
    Slots slots = target_021ed2ac;
    for (int i = 0; i < 3; i++) {
      int value =
          *(unsigned short *)(save + 6 * target_021a2cc4 + 2 * i + 0x2a98);
      target_021eaaec(&value, 0, 999);
      target_021eb0c8(scene, scene + 0x16288 + slots.slot[i] * 368, 3, value);
    }
    scene[0x2dc52] |= 128;
  } else
    scene[0x2dc52] &= ~128;
}
