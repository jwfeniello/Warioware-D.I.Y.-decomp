#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern int target_021a2ca8;
extern u8 target_021cad24[], target_020ca010[], target_021a2b66;
extern MemberCallbackRecord target_021ecd00[];
unsigned target_0203135c(int);

void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_02037bd4(u8 *, u8 *, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord);
}
extern "C" void ov012_021e2688_usa_ConfigureSelectionPrompt(u8 *scene,
                                                            u8 *control) {
  if (*(short *)(scene + 0x296a) == 0 && target_021a2ca8 &&
      !target_0203135c(*(int *)(target_021cad24 + 0xb2c))) {
    target_02005ba4(scene + 0x285c, 3);
    target_02038ab8(scene, 0xa0002, scene + 0x27e4, 608);
    MemberCallbackRecord callback = target_021ecd00[76];
    callback.encodedThisAdjustment -= 112;
    target_02038514(scene, target_020bfc00, callback);
  } else {
    target_02037bd4(scene, control, 0, 1, 0);
    target_02012198(scene + 0x1e414, 2, 16, 1, 1);
    MemberCallbackRecord callback = target_021ecd00[75];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x1e4c8) = callback;
    target_02005f8c(target_020ca010, 16);
    target_0200ee5c(scene + 0xcca4, 0, target_020bfc00);
    target_0200ee5c(scene + 0xd05c, 0, target_020bfc00);
    target_021a2b66 = 1;
  }
}
