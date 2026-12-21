#include "wwdiy/script_commands.h"

/* SCRIPT_OP_IF_COMPARE: jumps to a label when the comparison of two integers comes
 * out as expected. Operands: a, the operator's character (= ! < >), b, [expected],
 * label. */
extern "C" int ScriptCmdIfCompare(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  int a = 0;
  int b = 0;
  signed char operation = 0;
  u8 label = 0;
  u8 expected = 1;
  ReadScriptS32(proc, &a, SCRIPT_OPERAND(command, 0));
  ReadScriptOperator(proc, &operation, SCRIPT_OPERAND(command, 1));
  ReadScriptS32(proc, &b, SCRIPT_OPERAND(command, 2));
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 3));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 4));
  bool result;
  switch (operation) {
  case '=':
    result = a == b;
    break;
  case '!':
    result = a != b;
    break;
  case '<':
    result = a < b;
    break;
  case '>':
    result = a > b;
    break;
  default:
    result = !expected;
    break;
  }
  if (result == expected && label != EVENT_SCRIPT_NO_LABEL) {
    JumpToScriptLabel(&gTutorialScript, label, 0);
    return 0;
  }
  return 1;
}
