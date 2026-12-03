#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 unused : 4, pending : 1, open : 1, transition : 1, locked : 1;
};
struct Mode {
  u8 active : 1, flip : 1, unused : 6;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
extern int target_020c94f4[], target_020c0b64;
extern u8 target_021a2d24[];
void target_021eafa8(u8 *, int), target_0200ea20(u8 *, int),
    target_02042710(u8 *), target_021e73a0(u8 *),
    target_02041490(u8 *, u8 *, void *, int), target_02041bbc(u8 *, int),
    target_02042694(u8 *), target_021eae70(u8 *, int);
}

extern "C" void ov002_021e5ce4_usa_RefreshMenuPanelLayout(u8 *scene) {
  target_020c94f4[143] = 0;
  if (!((Mode *)(scene + 0x2dc53))->active)
    target_021e73a0(scene);
  if (((Flags *)(scene + 0x2dc52))->pending &&
      ((Mode *)(scene + 0x2dc53))->flip) {
    target_02041490(scene + 0x12854, target_021a2d24 + 0x3000,
                    target_020c0b64 == 4 ? *(void **)(scene + 0x21b08) : 0,
                    *(int *)(scene + 0x2dc48));
    ((Flags *)(scene + 0x2dc52))->pending = 0;
  }
  target_02041bbc(scene + 0x12854, ((Mode *)(scene + 0x2dc53))->flip);
  target_02042694(scene + 0x12854);
  MemberCallbackRecord p = target_021ef7c0[28];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x12b08) = p;
  *(short *)(scene + 0x15f0a) = 192 * ((Mode *)(scene + 0x2dc53))->flip;
  *(short *)(scene + 0x1607a) = 192 * ((Mode *)(scene + 0x2dc53))->flip;
  if (!((Flags *)(scene + 0x2dc52))->locked)
    target_021eae70(scene, 1);
  ((Flags *)(scene + 0x2dc52))->open = 0;
  ((Flags *)(scene + 0x2dc52))->transition = 0;
}
