#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
void target_0200ea20(u8 *, int), target_0203b2b8(u8 *, int),
    target_0203b330(u8 *);
}

extern "C" void ov006_021e1070_usa_ActivateSceneTextEditor(u8 *s) {
  target_0203b2b8(s + 0x5514, 0);
  MemberCallbackRecord cb0 = target_021e17a0[20];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 68420) = cb0;
  MemberCallbackRecord cb1 = target_021e17a0[10];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 68428) = cb1;
  MemberCallbackRecord cb2 = target_021e17a0[5];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 68436) = cb2;
  target_0200ea20(s + 0x5514, 1);
  target_0203b330(s + 0x5514);
}
