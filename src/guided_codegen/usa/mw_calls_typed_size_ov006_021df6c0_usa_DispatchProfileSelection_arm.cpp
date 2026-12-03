#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned u32;
#define FIELD_AT(p, t, k) (*(t)((u8 *)(p) + (k)))
extern "C" {
void target_02005f8c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
void target_02037bd4(u8 *, u8 *, int, int, int);
extern u8 target_020ca010[];
void target_021e053c(u8 *, u8 *);
extern MemberCallbackRecord target_021e17a0[];
}

extern "C" void ov006_021df6c0_usa_DispatchProfileSelection(u8 *scene,
                                                            u8 *widget) {

  u32 temp_r0;

  target_02037bd4(scene, widget, 0U, 1, 0);
  temp_r0 = FIELD_AT(scene, u32 *, 0x11BE4);
  switch (temp_r0) {
  default:
    break;
  case 0:
    target_02012198(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord firstCallback = target_021e17a0[18];
      firstCallback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = firstCallback;
    }
    return;
  case 1:
    target_02012198(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord secondCallback = target_021e17a0[3];
      secondCallback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = secondCallback;
    }
    return;
  case 2:
    target_02012198(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord cb2 = target_021e17a0[17];
      cb2.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = cb2;
    }
    return;
  case 3:
    target_02012198(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord cb3 = target_021e17a0[39];
      cb3.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = cb3;
    }
    return;
  case 4:
    target_021e053c(scene, widget);
    return;
  case 5:
    target_02012198(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord cb4 = target_021e17a0[38];
      cb4.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = cb4;
    }
    target_02005f8c(target_020ca010, 16);
    return;
  }
}
