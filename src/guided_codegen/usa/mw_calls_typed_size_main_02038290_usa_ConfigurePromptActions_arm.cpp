#include "src/guided_codegen/usa/prompt_setup.h"

extern "C" void main_02038290_usa_ConfigurePromptActions(
    u8 *scene, u8 *control, MemberCallbackRecord first,
    MemberCallbackRecord second, MemberCallbackRecord onOpen,
    MemberCallbackRecord onDismiss, MemberCallbackRecord onComplete) {
  MemberCallbackRecord opening = target_020c1478[25];
  opening.encodedThisAdjustment -= 112;
  target_020383e8(scene, opening, control, first, second, target_020bfc00,
                  onOpen, onDismiss, onComplete);
}
