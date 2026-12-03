#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021cc990[], target_021a2760[];
extern int target_021a2c7c;
void target_021e751c(u8 *),
    target_021e9c2c(u8 *, int, int, MemberCallbackRecord),
    target_021ea6d4(u8 *, u8 *), target_02043ae4(u8 *, int);
int target_02034e88(u8 *), target_0200c3cc(u8 *, int);
}

extern "C" void ov002_021e8fe4_usa_SetSceneTransitionMode(u8 *scene, int next) {
  target_021e751c(scene);
  target_021e9c2c(scene, 1, 6, target_020bfc00);
  target_021ea6d4(scene, scene + 0x1062c);
  if (target_02034e88(target_021cc990))
    target_02043ae4(scene + 0x23e8, target_0200c3cc(target_021a2760, 0x50005));
  target_021a2c7c = next;
}
