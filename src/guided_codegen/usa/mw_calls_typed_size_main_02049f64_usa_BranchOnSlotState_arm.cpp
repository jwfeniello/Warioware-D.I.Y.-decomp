/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BranchOnSlotState main_02049f64_usa_BranchOnSlotState
#define ResolveScriptVariableOperandS32 target_0204ce94
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"

extern "C" int BranchOnSlotState(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  u8 active = 0;
  u8 label = 0;
  ResolveScriptVariableOperandS32(script, &slot, command + 4);
  ReadScriptBoolean(script, &active, command + 12);
  ResolveScriptVariableOperandU8(script, &label, command + 20);
  // The cartridge checks both bounds with a conjunction here.
  if (slot < 0 && slot >= 5)
    return 0;
  if (label != 255) {
    if ((active && *(u8 **)(script + slot * 8 + 0x128)) ||
        (!active && !*(u8 **)(script + slot * 8 + 0x128))) {
      JumpToScriptLabel(gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
