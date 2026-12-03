#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
extern int target_021a2c64, target_021a2ba0, target_020c94f4[];
int target_0203127c(u8 *, int), target_02030fec(u8 *, int),
    target_0203135c(u8 *);
u8 *target_0200c3cc(u8 *, int);
void target_021fd148(u8 *, int, int), target_021fdd2c(u8 *, int, int, int),
    target_021ff4e0(u8 *, int), target_021fe188(u8 *),
    target_021fefd0(u8 *, int, int), target_021ff044(u8 *, int, int, int),
    target_021ff0c4(u8 *, int, int, int, int), target_021ff348(u8 *, int),
    target_021fefa4(u8 *, int), target_0200e4a4(u8 *),
    target_0200f084(u8 *, int, int, int, int), target_020176c4(u8 *, u8 *),
    target_02012198(u8 *, int, int, int, int);
}
extern "C" {
extern int target_021a2ba4;
extern MemberCallbackRecord target_02205524[];
int target_02031408(u8 *, int), target_02031200(u8 *, int, int),
    target_02031458(u8 *, int, int);
void target_021fda78(u8 *), target_021fecd4(u8 *), target_021feef0(u8 *),
    target_0200ef44(u8 *, int, int);
}

extern "C" void ov017_021fa038_usa_OpenFrameCopyGrid(u8 *scene) {
  scene[88] &= ~128;
  int frame = *(int *)(scene + 0xfbd0);
  bool first = frame == -1;
  target_021fd148(scene, target_021a2ba4, frame);
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int size = target_02030fec(*owner, target_021a2ba4);
  *(int *)(scene + 0xfbd4) = target_021a2ba4;
  target_021fdd2c(scene, size, 0, 0);
  target_021ff4e0(scene, size);
  target_021fda78(scene);
  target_021fecd4(scene);
  target_021feef0(scene);
  if (target_02031408(*owner, target_021a2c64) == 1) {
    int remaining = target_0203135c(*owner);
    target_021ff348(scene, remaining + target_02031200(*owner, target_021a2c64,
                                                       target_021a2ba0));
  }
  if (first) {
    int n = target_02031458(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
    target_021fe188(scene);
    target_021ff044(scene, 20, 1, n >= 1 ? 1 : 0);
    target_021ff0c4(scene, 20, 1, n >= 1 ? 1 : 0, 1);
  }
  target_0200f084(scene + 0xa918, 8, 0, 8, 4);
  target_0200ef44(scene + 0x35b0, 30, 23);
  {
    MemberCallbackRecord cb = target_02205524[7];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 12748) = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[64];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 13484) = cb;
  }
  target_020176c4(scene + 0x22e4, target_0200c3cc(target_021a2760, 0x110002));
}
