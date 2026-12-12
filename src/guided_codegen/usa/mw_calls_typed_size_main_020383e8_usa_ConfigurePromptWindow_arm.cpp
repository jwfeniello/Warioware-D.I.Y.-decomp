/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigurePromptWindow_020383e8 main_020383e8_usa_ConfigurePromptWindow
#define G2_GetBG1CharPtr target_02091228
#define DrawPromptWindowText target_02037ebc
#define gFont target_021a0a38
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_setup.h"

extern "C" void ConfigurePromptWindow_020383e8(
    u8 *scene, MemberCallbackRecord opening, u8 *control,
    MemberCallbackRecord first, MemberCallbackRecord second,
    MemberCallbackRecord third, MemberCallbackRecord onOpen,
    MemberCallbackRecord onDismiss, MemberCallbackRecord onComplete) {
  *(u8 **)(scene + 0x150) = control;
  *(MemberCallbackRecord *)(scene + 0x160) = first;
  *(MemberCallbackRecord *)(scene + 0x168) = second;
  *(MemberCallbackRecord *)(scene + 0x170) = third;
  *(MemberCallbackRecord *)(scene + 0x178) = onOpen;
  *(MemberCallbackRecord *)(scene + 0x180) = onDismiss;
  *(MemberCallbackRecord *)(scene + 0x188) = onComplete;
  *(short *)(scene + 0x196) = 12;
  u8 *tiles = G2_GetBG1CharPtr() + 32 * (*(unsigned short *)(scene + 0x148));
  int message = *(int *)(scene + 0x144);
  if (message)
    DrawPromptWindowText(*(u8 **)(scene + 0x14c), *(unsigned short *)(scene + 0x13c),
                    *(unsigned short *)(scene + 0x13e), message, tiles,
                    gFont, *(int *)(scene + 0x190));
  SetControlVisibility(scene + 0x19c, 1);
  *(int *)(scene + 0x1a8) = 0;
  *(MemberCallbackRecord *)(scene + 0x1f8) = opening;
  PlaySoundEffect(scene + 0x120, *(short *)(scene + 0x194));
  scene[0x574] &= ~128;
  scene[0x6e4] &= ~128;
  scene[0x854] &= ~128;
}
