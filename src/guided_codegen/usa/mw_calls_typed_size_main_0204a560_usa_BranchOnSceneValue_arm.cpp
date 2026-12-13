/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BranchOnSceneValue_0204a560 main_0204a560_usa_BranchOnSceneValue
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define DynamicCast target_020b6384
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"

extern "C" u8 target_020c2840[];

extern "C" int BranchOnSceneValue_0204a560(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(script, &expected, command + 4);
  ResolveScriptVariableOperandU8(script, &label, command + 12);
  if (label != 255) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c2840, -1);
    if (object && expected == (object[0x22456] || object[0x22457])) {
      JumpToScriptLabel(gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
