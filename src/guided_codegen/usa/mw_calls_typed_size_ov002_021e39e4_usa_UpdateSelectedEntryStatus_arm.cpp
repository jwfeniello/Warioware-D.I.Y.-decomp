#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_021a2c7c, target_021a2cc0, target_021a2cc4, target_021a2c04;
extern u8 target_021a4d24[], target_021a5d24[], target_021a2d24[],
    target_021cad24[];
extern MemberCallbackRecord target_021ef7c0[];
void target_02037bd4(u8 *, int, int, int, int),
    target_021e63c8(u8 *, MemberCallbackRecord, int),
    target_0202a478(u8 *, int, int, int);
signed char *target_021eb42c(u8 *, int, int, int);
int target_0202da58(u8 *), target_0202a48c(u8 *, int, int);
}

extern "C" void ov002_021e39e4_usa_UpdateSelectedEntryStatus(u8 *scene,
                                                             int mode) {
  target_02037bd4(scene, mode, 0, 1, 0);
  signed char *e =
      target_021eb42c(scene, target_021a2c7c, target_021a2cc0, target_021a2cc4);
  if (e) {
    u8 *data = target_021a2d24 + 0x3000;
    if (data && target_0202da58(data)) {
      MemberCallbackRecord p = target_021ef7c0[39];
      p.encodedThisAdjustment -= 112;
      target_021e63c8(scene, p, 0);
      u8 *save = target_021a2d24;
      if (e[0] == 1 && target_0202a48c(save, 0, e[1]) != 2) {
        target_0202a478(save, target_021a2c04, e[1], 2);
        target_021cad24[0xb08] = 1;
      }
    }
  }
}
