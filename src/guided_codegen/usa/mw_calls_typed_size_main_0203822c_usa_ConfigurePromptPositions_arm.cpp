
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void target_0203812c(u8 *, u8 *, MemberCallbackRecord,
                                MemberCallbackRecord, MemberCallbackRecord,
                                MemberCallbackRecord);
extern "C" void main_0203822c_usa_ConfigurePromptCallbacks(
    u8 *panel, u8 *control, MemberCallbackRecord a, MemberCallbackRecord b,
    MemberCallbackRecord c, MemberCallbackRecord d) {
  target_0203812c(panel, control, a, b, c, d);
  panel[0x4a0] = 1;
}
