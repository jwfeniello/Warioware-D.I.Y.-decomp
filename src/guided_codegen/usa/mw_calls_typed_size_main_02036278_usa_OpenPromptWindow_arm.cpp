/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenPromptWindow_02036278 main_02036278_usa_OpenPromptWindow
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SetCircleWindow target_02037f5c
#define NNS_G2dMapScrToCharText target_0208b14c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_window.h"
extern "C" void OpenPromptWindow_02036278(u8 *scene) {
  PromptLayer *layer = &target_021a0ae4;
  if (SetCircleWindow(scene, (*(int *)(scene + 0x1a8) >> 12) + 1,
                      *(short *)(scene + 0x130), *(short *)(scene + 0x132),
                      *(unsigned short *)(scene + 0x134),
                      *(unsigned short *)(scene + 0x136), (u8 *)layer,
                      *(int *)(scene + 0x140))) {
    if (*(PromptCallback *)(scene + 0x178))
      ((*(PromptReceiver **)(scene + 0x154))
           ->**(PromptCallback *)(scene + 0x178))(scene + 0x19c);
    NNS_G2dMapScrToCharText(layer->background, *(unsigned short *)(scene + 0x13c),
                    *(unsigned short *)(scene + 0x13e),
                    *(short *)(scene + 0x138), *(short *)(scene + 0x13a), 32,
                    *(unsigned short *)(scene + 0x148), 13);
    if (*(u8 **)(scene + 0x150))
      SetControlVisibility(*(u8 **)(scene + 0x150), 1);
    *(PromptCallback *)(scene + 0x1f8) = target_020bfc00;
    SetEntryAnimation(scene + 0x274, 0, 0);
    SetEntryAnimation(scene + 0x3e4, *(u8 *)(scene + 0x4a0), 0);
    SetControlVisibility(scene + 0x274, 1);
    SetControlVisibility(scene + 0x3e4, 1);
    *(short *)(scene + 0x28a) =
        (((*(short *)(scene + 0x132) + *(unsigned short *)(scene + 0x136)) *
          8) -
         20);
    *(short *)(scene + 0x3fa) =
        (((*(short *)(scene + 0x132) + *(unsigned short *)(scene + 0x136)) *
          8) -
         20);
  }
}
