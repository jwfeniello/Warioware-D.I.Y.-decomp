/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigurePromptPositions_02038a28 main_02038a28_usa_ConfigurePromptCallbacks
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */

#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void ConfigurePromptPositions_02038a28(
    u8 *panel, u8 *control, int text, int width, MemberCallbackRecord a,
    MemberCallbackRecord b, MemberCallbackRecord c) {
  SizePromptToText(panel, control, text, width, 1, 11, 12, 20);
  ConfigurePromptActions_02038290(panel, 0, a, b, gNoCallback, c, gNoCallback);
}
