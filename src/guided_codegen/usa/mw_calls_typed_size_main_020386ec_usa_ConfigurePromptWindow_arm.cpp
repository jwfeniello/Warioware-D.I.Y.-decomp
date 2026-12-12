/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigurePromptWindow_020386ec main_020386ec_usa_ConfigurePromptWindow
#define gNoCallback target_020bfc00
#define G2_GetBG1CharPtr target_02091228
#define DrawPromptWindowText target_02037ebc
#define gFont target_021a0a38
#define SetControlVisibility target_0200ea20
#define gSceneSteps target_020c1478
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_setup.h"

extern "C" void
ConfigurePromptWindow_020386ec(u8 *scene, u8 *control,
                                        MemberCallbackRecord onClose) {
  *(u8 **)(scene + 0x150) = control;
  *(MemberCallbackRecord *)(scene + 0x158) = onClose;
  *(MemberCallbackRecord *)(scene + 0x178) = gNoCallback;
  *(MemberCallbackRecord *)(scene + 0x180) = gNoCallback;
  u8 *tiles = G2_GetBG1CharPtr() + 32 * (*(unsigned short *)(scene + 0x148));
  int message = *(int *)(scene + 0x144);
  if (message)
    DrawPromptWindowText(*(u8 **)(scene + 0x14c), *(unsigned short *)(scene + 0x13c),
                    *(unsigned short *)(scene + 0x13e), message, tiles,
                    gFont, *(int *)(scene + 0x190));
  SetControlVisibility(scene + 0x19c, 1);
  *(int *)(scene + 0x1a8) = 0;
  MemberCallbackRecord opening = gSceneSteps[29];
  opening.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x1f8) = opening;
  PlaySoundEffect(scene + 0x120, *(short *)(scene + 0x194));
}
