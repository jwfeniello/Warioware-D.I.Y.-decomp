/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadSlotCoordinates main_02048cbc_usa_ReadSlotCoordinates
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
#define ResolveScriptVariableOperandS32 target_0204ce94
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"

extern "C" int ReadSlotCoordinates(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  u8 x = 0;
  u8 y = 0;
  ResolveScriptVariableOperandS32(script, &slot, command + 4);
  ResolveScriptVariableOperandU8(script, &x, command + 12);
  ResolveScriptVariableOperandU8(script, &y, command + 20);
  if (slot < 0 || slot >= 5)
    return 1;
  if (*(u8 **)(script + slot * 8 + 0x128)) {
    if (x < 8) {
      ScriptValue *var = GetScriptVariableSlot(gTutorialScript, x);
      if (var) {
        var->kind = 2;
        var->data.half = *(short *)(*(u8 **)(script + slot * 8 + 0x128) + 16);
      }
    }
    if (y < 8) {
      ScriptValue *var = GetScriptVariableSlot(gTutorialScript, y);
      if (var) {
        var->kind = 2;
        var->data.half = *(short *)(*(u8 **)(script + slot * 8 + 0x128) + 18);
      }
    }
  }
  return 1;
}
