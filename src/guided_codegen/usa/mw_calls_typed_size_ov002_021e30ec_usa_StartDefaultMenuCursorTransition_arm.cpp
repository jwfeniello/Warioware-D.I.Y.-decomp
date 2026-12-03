#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 target_021a2d24[], target_021cad24[], target_020c0b56;
extern int target_021a2c60;
extern MemberCallbackRecord target_021ef7c0[];
void target_02037bd4(u8 *, int, int, int, int), target_0202d760(u8 *),
    target_0202c25c(u8 *), target_021e63c8(u8 *, MemberCallbackRecord, int);
}

extern "C" void ov002_021e30ec_usa_StartDefaultMenuCursorTransition(u8 *scene,
                                                                    int arg) {
  target_02037bd4(scene, arg, 0, 1, 0);
  u8 *data = target_021a2d24 + 0x3000;
  if (data)
    target_0202d760(data);
  target_020c0b56 = 1;
  if (target_021a2c60 == 0 && target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  MemberCallbackRecord p = target_021ef7c0[120];
  p.encodedThisAdjustment -= 112;
  target_021e63c8(scene, p, 0);
}
