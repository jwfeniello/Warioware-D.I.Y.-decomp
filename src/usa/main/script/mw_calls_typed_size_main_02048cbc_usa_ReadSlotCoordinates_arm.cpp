/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdSlotPosition main_02048cbc_usa_ReadSlotCoordinates
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
#define gScriptCommand target_021cc998
#define ReadScriptS32 target_0204ce94
/* NAMES END */
#include "generated/script_command.h"

extern "C" int ScriptCmdSlotPosition(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  int slot = 0;
  u8 x = 0;
  u8 y = 0;
  ReadScriptS32(script, &slot, command + 4);
  ReadScriptU8(script, &x, command + 12);
  ReadScriptU8(script, &y, command + 20);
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
