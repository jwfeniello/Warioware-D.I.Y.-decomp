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

extern "C" void ov017_021f8e94_usa_BeginObjectFrameCreation(u8 *scene,
                                                            u8 *button) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (!target_02031458(*owner, target_021a2c64, *(int *)(scene + 0xfbd0))) {
    u8 *save = *owner;
    unsigned needed = target_0203127c(save, target_021a2c64);
    bool enough = (needed <= target_0203135c(save)) ? 1 : 0;
    if (!enough) {
      target_02005ba4(scene + 0x2668, 3);
      target_02038ab8(scene, 0x100003, scene + 0x2604, 512);
      MemberCallbackRecord cb = target_02205524[86];
      cb.encodedThisAdjustment -= 112;
      target_02038514(scene, target_020bfc00, cb);
      return;
    }
  }
  int frame = *(int *)(scene + 0xfbd0);
  target_021a2ba0 = frame;
  target_0202ed94(*owner, target_021a2c64, frame);
  target_02037bd4(scene, button, 0, 1, 0);
  *(int *)(scene + 68) = 0;
  MemberCallbackRecord cb = target_02205524[85];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 148) = cb;
  scene[88] |= 128;
}
