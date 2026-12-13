/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BranchOnIntegerComparison main_02049d00_usa_BranchOnIntegerComparison
#define ResolveScriptVariableOperandS8B target_0204d3b4
#define ResolveScriptVariableOperandS32 target_0204ce94
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void ResolveScriptVariableOperandS8B(u8 *, signed char *, const u8 *);
}

extern "C" int BranchOnIntegerComparison(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int lhs = 0;
  int rhs = 0;
  signed char op = 0;
  u8 label = 0;
  u8 expected = 1;
  ResolveScriptVariableOperandS32(script, &lhs, command + 4);
  ResolveScriptVariableOperandS8B(script, &op, command + 12);
  ResolveScriptVariableOperandS32(script, &rhs, command + 20);
  ReadScriptBoolean(script, &expected, command + 28);
  ResolveScriptVariableOperandU8(script, &label, command + 36);
  bool result;
  switch (op) {
  case '=':
    result = lhs == rhs;
    break;
  case '!':
    result = lhs != rhs;
    break;
  case '<':
    result = lhs < rhs;
    break;
  case '>':
    result = lhs > rhs;
    break;
  default:
    result = !expected;
    break;
  }
  if (result == expected && label != 255) {
    JumpToScriptLabel(gTutorialScript, label, 0);
    return 0;
  }
  return 1;
}
