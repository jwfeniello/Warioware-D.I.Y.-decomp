#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void target_0220276c(u8 *, MemberCallbackRecord, int, int, int),
    target_021fc004(u8 *, int, MemberCallbackRecord),
    target_02201e48(u8 *, int, int, int);
}
extern "C" void
ov005_021e67f0_usa_ConfigureSceneCallbacks(u8 *scene,
                                           MemberCallbackRecord callback) {
  target_0220276c(scene, callback, 0, scene[0x2620], 1);
  target_021fc004(scene, 0, target_020bfc00);
  target_02201e48(scene, 0, 0, 0);
}
