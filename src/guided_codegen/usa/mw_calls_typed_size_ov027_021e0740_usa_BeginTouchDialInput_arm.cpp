#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020c97d8[];
extern MemberCallbackRecord target_021e2180[];
u16 *target_020059b4(u8 *);
u16 target_0208fa18(int, int);
void target_02011960(u8 *, int, int), target_020346e8(u8 *, int);
}

extern "C" void ov027_021e0740_usa_BeginTouchDialInput(u8 *s, u8 *widget) {
  int x = target_020059b4(target_020c97d8)[0] - 32;
  int y = target_020059b4(target_020c97d8)[1] - 92;
  if (x * x + y * y < 144) {
    target_02011960(s + 0x2ad8, 0, 1);
    target_02011960(s + 0x2c48, 0, *(int *)(s + 0xd160) * 2 + 1);
    target_02011960(s + 0x2db8, 0, *(int *)(s + 0xd160) * 2 + 1);
    target_020346e8(s + 0xd1a4, *(int *)(s + 0xd160) * 32);
  } else {
    {
      MemberCallbackRecord action = target_021e2180[8];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(widget + 116) = action;
    }
    {
      MemberCallbackRecord action = target_021e2180[45];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(widget + 92) = action;
    }
    s[0xd19c] = 1;
    *(u16 *)(s + 0xd19e) = target_0208fa18(y, x);
  }
}
