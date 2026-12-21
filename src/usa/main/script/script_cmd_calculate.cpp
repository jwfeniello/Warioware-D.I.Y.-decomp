#include "wwdiy/script_commands.h"

/* SCRIPT_OP_CALCULATE: variable = a operator b, on integers. Operands: variable, a,
 * the operator's character (+ - * / % & ^ |), b. */
extern "C" int ScriptCmdCalculate(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 index = 0;
  int a = 0;
  int b = 0;
  signed char operation = 0;
  ReadScriptU8(proc, &index, SCRIPT_OPERAND(command, 0));
  ReadScriptS32(proc, &a, SCRIPT_OPERAND(command, 1));
  ReadScriptOperator(proc, &operation, SCRIPT_OPERAND(command, 2));
  ReadScriptS32(proc, &b, SCRIPT_OPERAND(command, 3));
  if (index >= EVENT_SCRIPT_VARIABLES)
    return 1;
  EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, index);
  if (!variable)
    return 1;
  variable->kind = EVENT_OPERAND_INT;
  switch (operation) {
  case '+':
    variable->data.word = a + b;
    break;
  case '-':
    variable->data.word = a - b;
    break;
  case '*':
    variable->data.word = a * b;
    break;
  case '/':
    variable->data.word = a / b;
    break;
  case '%':
    variable->data.word = a % b;
    break;
  case '&':
    variable->data.word = a & b;
    break;
  case '^':
    variable->data.word = a ^ b;
    break;
  case '|':
    variable->data.word = a | b;
    break;
  }
  return 1;
}
