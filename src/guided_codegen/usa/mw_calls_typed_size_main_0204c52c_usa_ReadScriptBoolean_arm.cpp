/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadScriptBoolean main_0204c52c_usa_ReadScriptBoolean
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"

extern "C" u8 ReadScriptBoolean(u8 *context, u8 *destination,
                                                  const ScriptValue *operand) {
  if (!operand)
    return *destination;
  switch (operand->kind) {
  case 0:
    *destination = operand->data.integer != 0;
    break;
  case 1:
    *destination = operand->data.integer != 0;
    break;
  case 2:
    *destination = operand->data.half != 0;
    break;
  case 3:
    *destination = operand->data.character != 0;
    break;
  case 4:
    *destination = operand->data.byte;
    break;
  case 6: {
    int index = operand->data.character;
    if (index >= 0 && index < 8)
      target_0204c52c(context, destination,
                      GetScriptVariableSlot(gTutorialScript, (u8)index));
    break;
  }
  }
  return *destination;
}
