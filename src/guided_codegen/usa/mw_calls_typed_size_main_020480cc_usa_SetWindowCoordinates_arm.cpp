/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWindowCoordinates main_020480cc_usa_SetWindowCoordinates
#define ComputeMenuWindowCoordinates target_02046830
#define ResolveScriptVariableOperandS32 target_0204ce94
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"

extern "C" {
void ComputeMenuWindowCoordinates(u8 *, int, int);
}

extern "C" int SetWindowCoordinates(u8 *script) {
  if (*(u8 **)(script + 0x124)) {
    u8 *command = (u8 *)&target_021cc998;
    int x = 0, y = 0;
    ResolveScriptVariableOperandS32(script, &x, command + 4);
    ResolveScriptVariableOperandS32(script, &y, command + 12);
    ComputeMenuWindowCoordinates(*(u8 **)(script + 0x124), x, y);
  }
  return 1;
}
