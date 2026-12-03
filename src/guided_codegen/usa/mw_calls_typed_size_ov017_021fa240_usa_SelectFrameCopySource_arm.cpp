#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
unsigned short target_0203135c(u8 *), target_0203127c(u8 *, int);
int target_02031458(u8 *, int, int), target_02031868(int);
void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_0202ed94(u8 *, int, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_021ff414(u8 *, int), target_0200f274(u8 *, int),
    target_021ff348(u8 *, int), target_0200ee2c(u8 *, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_0200f084(u8 *, int, int, int, int);
}
extern "C" {
extern int target_021a2ba4;
int target_02030fec(u8 *, int);
void target_0200f144(u8 *, u8 *, int, int), target_021feef0(u8 *),
    target_021fdd2c(u8 *, int, int, int), target_021ff4e0(u8 *, int);
}

extern "C" void ov017_021fa240_usa_SelectFrameCopySource(u8 *scene,
                                                         u8 *button) {
  int frame = button[188] - 20;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (target_02031458(*owner, target_021a2ba4, frame) &&
      *(int *)(scene + 0xfbd0) != frame) {
    *(int *)(scene + 0xfbd0) = frame;
    {
      MemberCallbackRecord cb = target_02205524[63];
      cb.encodedThisAdjustment -= 112;
      target_0200ee5c(scene + 0x9ec8, 0, cb);
    }
    {
      MemberCallbackRecord cb = target_02205524[22];
      cb.encodedThisAdjustment -= 112;
      target_0200ee5c(scene + 0xa280, 0, cb);
    }
    target_0200f144(scene + 0x6488, button, 8, 4);
    target_0200f144(scene + 0x65f8, button, 8, 4);
    target_021feef0(scene);
    int size = target_02030fec(*owner, target_021a2ba4);
    *(int *)(scene + 0xfbd4) = target_021a2ba4;
    target_021fdd2c(scene, size, 0, 0);
    target_021ff4e0(scene, size);
    target_02005ba4(scene + 0x2668, 14);
  }
}
