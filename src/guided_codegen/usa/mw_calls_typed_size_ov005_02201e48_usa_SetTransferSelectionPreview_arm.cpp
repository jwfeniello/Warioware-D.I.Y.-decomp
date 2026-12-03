#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2b80, target_021a2bd0;
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205fa0[];
int target_021f5b68(u8 *, int);
void target_022022b0(u8 *), target_02042710(u8 *), target_0200e360(u8 *),
    target_0200ea20(u8 *, int);
}

extern "C" void ov005_02201e48_usa_SetTransferSelectionPreview(u8 *s, int open,
                                                               int hide,
                                                               int type) {
  if (open) {
    *(int *)(s + 0x28e3c) = type;
    switch (type) {
    case 0:
      *(int *)(s + 0x28e30) = *(int *)(s + 0x25cc);
      *(int *)(s + 0x28e34) = -1;
      s[0x28e38] = s[0x25ab];
      break;
    case 1:
      *(int *)(s + 0x28e30) = target_021a2b80;
      *(int *)(s + 0x28e34) = target_021a2bd0;
      s[0x28e38] = 0;
      break;
    case 2:
      *(int *)(s + 0x28e30) = target_021a2b80;
      *(int *)(s + 0x28e34) = target_021a2bd0;
      s[0x28e38] = 1;
      break;
    case 3:
      *(int *)(s + 0x28e30) = 0;
      *(int *)(s + 0x28e34) =
          target_021f5b68(s, *(int *)(target_021a2b90 + 0xf84));
      s[0x28e38] = 0;
      break;
    case 4:
      *(int *)(s + 0x28e30) = 0;
      *(int *)(s + 0x28e34) =
          target_021f5b68(s, *(int *)(target_021a2b90 + 0xf84));
      s[0x28e38] = 1;
      break;
    }
    target_022022b0(s);
    s[0x28e11] = 1;
    *(int *)(s + 0x28e2c) = 0;
  } else {
    target_022022b0(s);
    target_02042710(s + 0x22bdc);
    MemberCallbackRecord action = target_02205fa0[97];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x22e90) = action;
    *(int *)(s + 0x2554) = 0;
    if (hide) {
      target_0200e360(s + 0x22bdc);
      target_0200ea20(s + 0x22bdc, 0);
    }
  }
}
