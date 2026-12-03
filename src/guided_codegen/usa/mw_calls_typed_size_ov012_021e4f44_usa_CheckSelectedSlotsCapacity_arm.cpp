#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ecd00[], target_020bfc00;
extern u8 *target_021cb850, target_021cad24[], target_021b5d24[],
    target_021a2760[], target_021a0ad0[];
extern u8 target_021a2d24[];
extern int target_021a2ca8, target_021a2c98;
unsigned short target_02031188(u8 *, int), target_0203135c(u8 *);
int target_02031200(u8 *, int, int), target_0200c3cc(u8 *, int),
    target_02030de4(u8 *);
void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_02037bd4(u8 *, int, int, int, int), target_0200f274(u8 *, int),
    target_02038ca0(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_0200f084(u8 *, int, int, int, int), target_0200ee2c(u8 *, int),
    target_021e3f2c(u8 *), target_02008e20(u8 *, int),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int);
}

extern "C" void ov012_021e4f44_usa_CheckSelectedSlotsCapacity(u8 *scene,
                                                              int event) {
  unsigned short available = target_0203135c(target_021b5d24);
  int needed = 0;
  for (int i = 0; i < 4; i++)
    if ((scene + i)[0x1e828])
      needed += target_02031200(*(u8 **)(target_021cad24 + 0xb2c),
                                target_021a2c98, i);
  if (available >= needed) {
    target_02037bd4(scene, event, 0, 1, 0);
    scene[0xcb0] &= ~1;
    target_0200f084(scene + 0xd6f4, 72, 0, 8, 4);
    target_0200ee2c(scene + 0xd6f4, 0);
    scene[88] |= 128;
    target_0200f274(scene + 56, 8);
    MemberCallbackRecord cb = target_021ecd00[46];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
    target_0200ee2c(scene + 0x8e54, 0);
  } else {
    target_02005ba4(scene + 0x285c, 3);
    target_02038ab8(scene, 655362, scene + 0x27f8, 0x260);
    MemberCallbackRecord cb = target_021ecd00[45];
    cb.encodedThisAdjustment -= 112;
    target_02038514(scene, target_020bfc00, cb);
  }
}
