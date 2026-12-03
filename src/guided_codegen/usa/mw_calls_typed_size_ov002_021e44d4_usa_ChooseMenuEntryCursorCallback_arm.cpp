#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 target_021a2d24[], target_021cad24[];
extern int target_021a2c04, target_021a2be0, target_021a2b94, target_021a2c7c,
    target_021a2cc4;
extern MemberCallbackRecord target_021ef7c0[];
int target_0202da58(u8 *), target_0202a48c(u8 *, int, int),
    target_021ec65c(u8 *);
void target_02037bd4(u8 *, int, int, int, int),
    target_021e63c8(u8 *, MemberCallbackRecord, int),
    target_0202a478(u8 *, int, int, int), target_020401b0(u8 *);
}

extern "C" void
ov002_021e44d4_usa_ChooseMenuEntryCursorCallback(u8 *scene, int selection) {
  u8 *data = target_021a2d24 + 0x3000;
  if (data && target_0202da58(data) && target_021ec65c(scene)) {
    target_02037bd4(scene, selection, 0, 1, 0);
    target_021a2c7c = *(int *)(scene + 0x21ab4);
    target_021a2cc4 = *(int *)(scene + 0x21ab8);
    if (target_021a2b94 == 0 && target_021a2c04 == 1) {
      MemberCallbackRecord p = target_021ef7c0[83];
      p.encodedThisAdjustment -= 112;
      target_021e63c8(scene, p, 0);
    } else {
      MemberCallbackRecord p = target_021ef7c0[82];
      p.encodedThisAdjustment -= 112;
      target_021e63c8(scene, p, 0);
    }
  }
}
