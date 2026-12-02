#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void target_0204d3b4(u8 *, signed char *, const u8 *);
}

extern "C" int main_02049b74_usa_EvaluateIntegerCommand(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 dest = 0;
  int lhs = 0;
  int rhs = 0;
  signed char op = 0;
  target_0204c6d4(script, &dest, command + 4);
  target_0204ce94(script, &lhs, command + 12);
  target_0204d3b4(script, &op, command + 20);
  target_0204ce94(script, &rhs, command + 28);
  if (dest >= 8)
    return 1;
  ScriptValue *var = target_02048db8(target_021cc990, dest);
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
