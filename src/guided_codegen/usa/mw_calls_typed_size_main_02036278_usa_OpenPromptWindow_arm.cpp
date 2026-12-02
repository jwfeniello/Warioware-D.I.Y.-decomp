#include "src/guided_codegen/usa/prompt_window.h"
extern "C" void main_02036278_usa_OpenPromptWindow(u8 *scene) {
  PromptLayer *layer = &target_021a0ae4;
  if (target_02037f5c(scene, (*(int *)(scene + 0x1a8) >> 12) + 1,
                      *(short *)(scene + 0x130), *(short *)(scene + 0x132),
                      *(unsigned short *)(scene + 0x134),
                      *(unsigned short *)(scene + 0x136), (u8 *)layer,
                      *(int *)(scene + 0x140))) {
    if (*(PromptCallback *)(scene + 0x178))
      ((*(PromptReceiver **)(scene + 0x154))
           ->**(PromptCallback *)(scene + 0x178))(scene + 0x19c);
    target_0208b14c(layer->background, *(unsigned short *)(scene + 0x13c),
                    *(unsigned short *)(scene + 0x13e),
                    *(short *)(scene + 0x138), *(short *)(scene + 0x13a), 32,
                    *(unsigned short *)(scene + 0x148), 13);
    if (*(u8 **)(scene + 0x150))
      target_0200ea20(*(u8 **)(scene + 0x150), 1);
    *(PromptCallback *)(scene + 0x1f8) = target_020bfc00;
    target_02011960(scene + 0x274, 0, 0);
    target_02011960(scene + 0x3e4, *(u8 *)(scene + 0x4a0), 0);
    target_0200ea20(scene + 0x274, 1);
    target_0200ea20(scene + 0x3e4, 1);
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
