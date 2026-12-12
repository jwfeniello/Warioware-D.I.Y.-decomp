/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScriptSlotFlags main_02048528_usa_SetScriptSlotFlags
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandS32 target_0204ce94
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
struct SlotFlags {
  u8 a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, reserved : 2;
};

extern "C" int SetScriptSlotFlags(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  u8 c = 0, b = 0, d = 0, e = 0, f = 0;
  ResolveScriptVariableOperandS32(script, &slot, command + 4);
  ReadScriptBoolean(script, &c, command + 12);
  ReadScriptBoolean(script, &b, command + 20);
  ReadScriptBoolean(script, &d, command + 28);
  ReadScriptBoolean(script, &e, command + 36);
  ReadScriptBoolean(script, &f, command + 44);
  if (slot < 0 || slot >= 4)
    return 1;
  if (*(u8 **)(script + slot * 8 + 0x128)) {
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).c = c;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).b = b;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).d = d;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).e = e;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).f = f;
  }
  return 1;
}
