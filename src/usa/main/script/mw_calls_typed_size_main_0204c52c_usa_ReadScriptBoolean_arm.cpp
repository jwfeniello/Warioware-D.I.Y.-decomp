/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadScriptBoolean main_0204c52c_usa_ReadScriptBoolean
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/script_commands.h"

/* Reads a script command's operand as a boolean: stores 0 or 1 in *value and
 * returns it. A variable operand is looked up and read in turn; a missing or
 * unused one leaves *value, where the caller has put the default. */
extern "C" u8 ReadScriptBoolean(EventProc *proc, u8 *value,
                                const EventScriptOperand *operand) {
  if (!operand)
    return *value;
  switch (operand->kind) {
  case EVENT_OPERAND_INT:
    *value = operand->data.word != 0;
    break;
  case EVENT_OPERAND_INT_1:
    *value = operand->data.word != 0;
    break;
  case EVENT_OPERAND_SHORT:
    *value = operand->data.half != 0;
    break;
  case EVENT_OPERAND_CHAR:
    *value = operand->data.signedByte != 0;
    break;
  case EVENT_OPERAND_BYTE:
    *value = operand->data.unsignedByte;
    break;
  case EVENT_OPERAND_VARIABLE: {
    int index = operand->data.signedByte;
    if (index >= 0 && index < EVENT_SCRIPT_VARIABLES)
      target_0204c52c(proc, value,
                      GetScriptVariableSlot(&gTutorialScript, (u8)index));
    break;
  }
  }
  return *value;
}
