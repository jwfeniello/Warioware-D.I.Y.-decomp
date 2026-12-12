/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginTouchDialInput ov027_021e0740_usa_BeginTouchDialInput
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define FX_Atan2Idx target_0208fa18
#define InitTempoTiming target_020346e8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 gTouchInput[];
extern MemberCallbackRecord target_021e2180[];
u16 *GetTouchPosition(u8 *);
u16 FX_Atan2Idx(int, int);
void SetEntryAnimation(u8 *, int, int), InitTempoTiming(u8 *, int);
}

extern "C" void BeginTouchDialInput(u8 *s, u8 *widget) {
  int x = GetTouchPosition(gTouchInput)[0] - 32;
  int y = GetTouchPosition(gTouchInput)[1] - 92;
  if (x * x + y * y < 144) {
    SetEntryAnimation(s + 0x2ad8, 0, 1);
    SetEntryAnimation(s + 0x2c48, 0, *(int *)(s + 0xd160) * 2 + 1);
    SetEntryAnimation(s + 0x2db8, 0, *(int *)(s + 0xd160) * 2 + 1);
    InitTempoTiming(s + 0xd1a4, *(int *)(s + 0xd160) * 32);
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
    *(u16 *)(s + 0xd19e) = FX_Atan2Idx(y, x);
  }
}
