#include "src/guided_codegen/usa/prompt_setup.h"

extern "C" void
main_02038514_usa_ConfigurePromptWindow(u8 *scene, MemberCallbackRecord onClose,
                                        MemberCallbackRecord onOpen) {
  *(u8 **)(scene + 0x150) = 0;
  *(MemberCallbackRecord *)(scene + 0x158) = onClose;
  *(MemberCallbackRecord *)(scene + 0x178) = onOpen;
  *(MemberCallbackRecord *)(scene + 0x180) = target_020bfc00;
  u8 *tiles = target_02091228() + 32 * (*(unsigned short *)(scene + 0x148));
  int message = *(int *)(scene + 0x144);
  if (message)
    target_02037ebc(*(u8 **)(scene + 0x14c), *(unsigned short *)(scene + 0x13c),
                    *(unsigned short *)(scene + 0x13e), message, tiles,
                    target_021a0a38, *(int *)(scene + 0x190));
  target_0200ea20(scene + 0x19c, 1);
  *(int *)(scene + 0x1a8) = 0;
  MemberCallbackRecord opening = target_020c1478[31];
  opening.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x1f8) = opening;
  target_02005ba4(scene + 0x120, *(short *)(scene + 0x194));
}
