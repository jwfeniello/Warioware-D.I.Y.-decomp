#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern MemberCallbackRecord target_021dfa00[];
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02043ae4(u8 *, int);
}
extern "C" void ov003_021df04c_usa_ConfigureScenePrompt(u8 *scene,
                                                        u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = target_020bfc00;
  MemberCallbackRecord callback = target_021dfa00[8];
  callback.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(control + 0x5c) = callback;
  target_02043ae4(scene + 0x23e8, target_0200c3cc(target_021a2760, 0x220000));
}
