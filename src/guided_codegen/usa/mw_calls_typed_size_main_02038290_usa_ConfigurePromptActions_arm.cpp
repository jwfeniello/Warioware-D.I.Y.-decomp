/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigurePromptActions_02038290 main_02038290_usa_ConfigurePromptActions
#define gSceneSteps target_020c1478
#define ConfigurePromptWindow_020383e8 target_020383e8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_setup.h"

extern "C" void ConfigurePromptActions_02038290(
    u8 *scene, u8 *control, MemberCallbackRecord first,
    MemberCallbackRecord second, MemberCallbackRecord onOpen,
    MemberCallbackRecord onDismiss, MemberCallbackRecord onComplete) {
  MemberCallbackRecord opening = gSceneSteps[25];
  opening.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020383e8(scene, opening, control, first, second, gNoCallback,
                  onOpen, onDismiss, onComplete);
}
