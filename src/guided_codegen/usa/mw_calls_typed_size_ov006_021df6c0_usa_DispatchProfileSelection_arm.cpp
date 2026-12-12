/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchProfileSelection ov006_021df6c0_usa_DispatchProfileSelection
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define ActivateButtonAndPlaySound target_02037bd4
#define SetupPrompt_021e053c target_021e053c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned u32;
#define FIELD_AT(p, t, k) (*(t)((u8 *)(p) + (k)))
extern "C" {
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
extern u8 target_020ca010[];
void SetupPrompt_021e053c(u8 *, u8 *);
extern MemberCallbackRecord target_021e17a0[];
}

extern "C" void DispatchProfileSelection(u8 *scene,
                                                            u8 *widget) {

  u32 temp_r0;

  ActivateButtonAndPlaySound(scene, widget, 0U, 1, 0);
  temp_r0 = FIELD_AT(scene, u32 *, 0x11BE4);
  switch (temp_r0) {
  default:
    break;
  case 0:
    ShowControlWithParams(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord firstCallback = target_021e17a0[18];
      firstCallback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = firstCallback;
    }
    return;
  case 1:
    ShowControlWithParams(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord secondCallback = target_021e17a0[3];
      secondCallback.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = secondCallback;
    }
    return;
  case 2:
    ShowControlWithParams(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord cb2 = target_021e17a0[17];
      cb2.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = cb2;
    }
    return;
  case 3:
    ShowControlWithParams(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord cb3 = target_021e17a0[39];
      cb3.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = cb3;
    }
    return;
  case 4:
    SetupPrompt_021e053c(scene, widget);
    return;
  case 5:
    ShowControlWithParams(scene + 0x5438, 2, 0x10, 8, 1U);
    {
      MemberCallbackRecord cb4 = target_021e17a0[38];
      cb4.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 0x54EC) = cb4;
    }
    ResetMenuSoundState(target_020ca010, 16);
    return;
  }
}
