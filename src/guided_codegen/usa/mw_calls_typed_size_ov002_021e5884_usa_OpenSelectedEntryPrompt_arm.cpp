#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern int target_021a2cc4;
extern u8 target_021a2760[];
void target_0200ea20(u8 *, int), target_0200ef78(u8 *, u8 *),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int target_0200c3cc(u8 *, int);
}

extern "C" void ov002_021e5884_usa_OpenSelectedEntryPrompt(u8 *scene,
                                                           u8 *widget) {
  scene[88] &= ~128;
  *(MemberCallbackRecord *)(widget + 164) = target_020bfc00;
  *(MemberCallbackRecord *)(widget + 180) = target_020bfc00;
  target_0200ea20(scene + 0xcfe4, 1);
  target_0200ef78(scene + 0xcfe4, scene + 0xb044 + target_021a2cc4 * 368);
  target_020388fc(scene, scene + 0x2728,
                  target_0200c3cc(target_021a2760, 0x5005c), 768, 1, 11, 12,
                  20);
  target_02038514(scene, target_020bfc00, target_020bfc00);
}
