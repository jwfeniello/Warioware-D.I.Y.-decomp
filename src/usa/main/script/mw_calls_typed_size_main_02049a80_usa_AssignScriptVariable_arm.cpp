/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdAssign main_02049a80_usa_AssignScriptVariable
#define gScriptVariables target_021cc9dc
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/script_commands.h"
extern "C" {
extern EventScriptOperand gScriptVariables[];
}

/* SCRIPT_OP_ASSIGN: variable = value. The variable takes the kind of the value too;
 * from another variable it takes both. Operands: variable, value. */
extern "C" int ScriptCmdAssign(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 index = 0;
  ReadScriptU8(proc, &index, SCRIPT_OPERAND(command, 0));
  if (index >= EVENT_SCRIPT_VARIABLES)
    return 1;
  EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, index);
  if (!variable)
    return 1;
  EventScriptOperand &source = *(EventScriptOperand *)SCRIPT_OPERAND(command, 1);
  variable->kind = source.kind;
  switch (variable->kind) {
  case EVENT_OPERAND_INT:
    variable->data.word = source.data.word;
    break;
  case EVENT_OPERAND_INT_1:
    variable->data.word = source.data.word;
    break;
  case EVENT_OPERAND_SHORT:
    variable->data.half = source.data.half;
    break;
  case EVENT_OPERAND_CHAR:
    variable->data.signedByte = source.data.signedByte;
    break;
  case EVENT_OPERAND_BYTE:
    variable->data.unsignedByte = source.data.unsignedByte;
    break;
  case EVENT_OPERAND_VARIABLE: {
    unsigned other = source.data.unsignedByte;
    if (other >= EVENT_SCRIPT_VARIABLES)
      return 1;
    EventScriptOperand *from = other < EVENT_SCRIPT_VARIABLES ? gScriptVariables + other : 0;
    variable->kind = from->kind;
    variable->data.word = from->data.word;
    break;
  }
  }
  return 1;
}
