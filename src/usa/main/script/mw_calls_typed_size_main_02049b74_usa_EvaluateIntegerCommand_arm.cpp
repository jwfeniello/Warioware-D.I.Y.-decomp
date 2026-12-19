/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCalculate main_02049b74_usa_EvaluateIntegerCommand
#define ReadScriptOperator target_0204d3b4
#define ReadScriptS32 target_0204ce94
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
void ReadScriptOperator(u8 *, signed char *, const u8 *);
}

extern "C" int ScriptCmdCalculate(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 dest = 0;
  int lhs = 0;
  int rhs = 0;
  signed char op = 0;
  ReadScriptU8(script, &dest, command + 4);
  ReadScriptS32(script, &lhs, command + 12);
  ReadScriptOperator(script, &op, command + 20);
  ReadScriptS32(script, &rhs, command + 28);
  if (dest >= 8)
    return 1;
  ScriptValue *var = GetScriptVariableSlot(gTutorialScript, dest);
  if (!var)
    return 1;
  var->kind = 0;
  switch (op) {
  case '+':
    var->data.integer = lhs + rhs;
    break;
  case '-':
    var->data.integer = lhs - rhs;
    break;
  case '*':
    var->data.integer = lhs * rhs;
    break;
  case '/':
    var->data.integer = lhs / rhs;
    break;
  case '%':
    var->data.integer = lhs % rhs;
    break;
  case '&':
    var->data.integer = lhs & rhs;
    break;
  case '^':
    var->data.integer = lhs ^ rhs;
    break;
  case '|':
    var->data.integer = lhs | rhs;
    break;
  }
  return 1;
}
