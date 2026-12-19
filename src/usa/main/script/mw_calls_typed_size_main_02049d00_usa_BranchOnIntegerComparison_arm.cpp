/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfCompare main_02049d00_usa_BranchOnIntegerComparison
#define ReadScriptOperator target_0204d3b4
#define ReadScriptS32 target_0204ce94
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
void ReadScriptOperator(u8 *, signed char *, const u8 *);
}

extern "C" int ScriptCmdIfCompare(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  int lhs = 0;
  int rhs = 0;
  signed char op = 0;
  u8 label = 0;
  u8 expected = 1;
  ReadScriptS32(script, &lhs, command + 4);
  ReadScriptOperator(script, &op, command + 12);
  ReadScriptS32(script, &rhs, command + 20);
  ReadScriptBoolean(script, &expected, command + 28);
  ReadScriptU8(script, &label, command + 36);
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
