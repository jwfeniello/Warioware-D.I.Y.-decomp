/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEntryScoreDigits ov002_021eafa8_usa_ShowEntryScoreDigits
#define MicrogameRuntimeScene_DestructorThunk_021ed2ac target_021ed2ac
#define SetControlVisibility target_0200ea20
#define AnimateEntryScoreWidget target_021e65f4
#define ClampInt_021eaaec target_021eaaec
#define DisplayMenuNumber target_021eb0c8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Slots {
  int slot[3];
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern Slots MicrogameRuntimeScene_DestructorThunk_021ed2ac;
extern int target_021a2c60, target_021a2cc4;
extern u8 target_021a2d24[];
void SetControlVisibility(u8 *, int), AnimateEntryScoreWidget(u8 *, u8 *, int),
    ClampInt_021eaaec(int *, int, int), DisplayMenuNumber(u8 *, u8 *, int, int);
}

extern "C" void ShowEntryScoreDigits(u8 *scene, int show) {
  *(MemberCallbackRecord *)(scene + 0x1620c) = target_020bfc00;
  if (!target_021a2c60) {
    SetControlVisibility(scene + 0x161b0, 1);
    AnimateEntryScoreWidget(scene, scene + 0x161b0, show);
  }
  if (show) {
    u8 *save = (u8 *)target_021a2d24;
    Slots slots = MicrogameRuntimeScene_DestructorThunk_021ed2ac;
    for (int i = 0; i < 3; i++) {
      int value =
          *(unsigned short *)(save + 6 * target_021a2cc4 + 2 * i + 0x2a98);
      ClampInt_021eaaec(&value, 0, 999);
      DisplayMenuNumber(scene, scene + 0x16288 + slots.slot[i] * 368, 3, value);
    }
    scene[0x2dc52] |= 128;
  } else
    scene[0x2dc52] &= ~128;
}
