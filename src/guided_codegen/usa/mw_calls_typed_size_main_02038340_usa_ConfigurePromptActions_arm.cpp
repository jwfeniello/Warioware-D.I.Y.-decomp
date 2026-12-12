/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigurePromptActions_02038340 main_02038340_usa_ConfigurePromptActions
#define gSceneSteps target_020c1478
#define ConfigurePromptWindow_020383e8 target_020383e8
/* NAMES END */
#include "src/guided_codegen/usa/prompt_setup.h"

extern "C" void ConfigurePromptActions_02038340(
    u8 *scene, u8 *control, MemberCallbackRecord first,
    MemberCallbackRecord second, MemberCallbackRecord third,
    MemberCallbackRecord onOpen, MemberCallbackRecord onDismiss,
    MemberCallbackRecord onComplete) {
  MemberCallbackRecord opening = gSceneSteps[32];
  opening.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020383e8(scene, opening, control, first, second, third, onOpen,
                  onDismiss, onComplete);
}
