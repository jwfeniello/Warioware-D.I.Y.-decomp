/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigurePromptPositions_0203822c main_0203822c_usa_ConfigurePromptCallbacks
#define ConfigurePromptWindow_0203812c target_0203812c
/* NAMES END */

#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord,
                                MemberCallbackRecord, MemberCallbackRecord,
                                MemberCallbackRecord);
extern "C" void ConfigurePromptPositions_0203822c(
    u8 *panel, u8 *control, MemberCallbackRecord a, MemberCallbackRecord b,
    MemberCallbackRecord c, MemberCallbackRecord d) {
  ConfigurePromptWindow_0203812c(panel, control, a, b, c, d);
  panel[0x4a0] = 1;
}
