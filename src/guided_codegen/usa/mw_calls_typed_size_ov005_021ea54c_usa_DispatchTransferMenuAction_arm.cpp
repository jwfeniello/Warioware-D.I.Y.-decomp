#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_020bfc00, target_02205a90,
    target_022057a0;
void target_022007c8(void *, MemberCallbackRecord, MemberCallbackRecord, int);
}
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_02205bc8;
extern u8 target_020ca010[];
void target_02201bec(u8 *, int, int), target_02012198(u8 *, int, int, int, int),
    target_02005f8c(u8 *, int),
    target_021fbd50(u8 *, int, MemberCallbackRecord, int);
}

extern "C" void ov005_021ea54c_usa_DispatchTransferMenuAction(u8 *s) {
  MemberCallbackRecord cb;
  switch (*(int *)(s + 0x25ec)) {
  case 0:
  case 1:
    target_02201bec(s, 1, 1);
    target_022007c8(s, target_02205bc8, target_02204fa0[388], 0);
    return;
  case 2: {
    *(int *)(s + 0x28868) = 48;
    target_02012198(s + 0x287a0, 2, 16, 8, 0);
    MemberCallbackRecord cb = target_02204fa0[387];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x28854) = cb;
    target_02005f8c(target_020ca010, 16);
    return;
  }
  case 3:
    cb = target_02204fa0[386];
    break;
  default:
    return;
  }
  target_021fbd50(s, 0, *(MemberCallbackRecord *)&cb, 1);
}
