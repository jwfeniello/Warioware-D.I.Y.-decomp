/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdAssign main_02049a80_usa_AssignScriptVariable
#define gScriptVariables target_021cc9dc
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern ScriptValue gScriptVariables[];
}

extern "C" int ScriptCmdAssign(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 slot = 0;
  ReadScriptU8(script, &slot, command + 4);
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
    ScriptValue *other = i < 8 ? gScriptVariables + i : 0;
    out->kind = other->kind;
    out->data.integer = other->data.integer;
    break;
  }
  }
  return 1;
}
