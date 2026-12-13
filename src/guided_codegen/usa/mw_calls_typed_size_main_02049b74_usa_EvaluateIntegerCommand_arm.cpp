/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EvaluateIntegerCommand main_02049b74_usa_EvaluateIntegerCommand
#define ResolveScriptVariableOperandS8B target_0204d3b4
#define ResolveScriptVariableOperandS32 target_0204ce94
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void ResolveScriptVariableOperandS8B(u8 *, signed char *, const u8 *);
}

extern "C" int EvaluateIntegerCommand(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 dest = 0;
  int lhs = 0;
  int rhs = 0;
  signed char op = 0;
  ResolveScriptVariableOperandU8(script, &dest, command + 4);
  ResolveScriptVariableOperandS32(script, &lhs, command + 12);
  ResolveScriptVariableOperandS8B(script, &op, command + 20);
  ResolveScriptVariableOperandS32(script, &rhs, command + 28);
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
