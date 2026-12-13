/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AssignScriptVariable main_02049a80_usa_AssignScriptVariable
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern ScriptValue target_021cc9dc[];
}

extern "C" int AssignScriptVariable(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 slot = 0;
  ResolveScriptVariableOperandU8(script, &slot, command + 4);
  if (slot >= 8)
    return 1;
  ScriptValue *out = GetScriptVariableSlot(gTutorialScript, slot);
  if (!out)
    return 1;
  ScriptValue &source = *(ScriptValue *)(command + 12);
  out->kind = source.kind;
  switch (out->kind) {
  case 0:
    out->data.integer = source.data.integer;
    break;
  case 1:
    out->data.integer = source.data.integer;
    break;
  case 2:
    out->data.half = source.data.half;
    break;
  case 3:
    out->data.character = source.data.character;
    break;
  case 4:
    out->data.byte = source.data.byte;
    break;
  case 6: {
    unsigned i = source.data.byte;
    if (i >= 8)
      return 1;
    ScriptValue *other = i < 8 ? target_021cc9dc + i : 0;
    out->kind = other->kind;
    out->data.integer = other->data.integer;
    break;
  }
  }
  return 1;
}
