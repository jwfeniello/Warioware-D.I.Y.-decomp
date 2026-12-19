/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMaskWindow main_020480cc_usa_SetWindowCoordinates
#define SelectMaskWindow target_02046830
#define ReadScriptS32 target_0204ce94
#define gScriptCommand target_021cc998
/* NAMES END */
#include "generated/script_command.h"

extern "C" {
void SelectMaskWindow(u8 *, int, int);
}

extern "C" int ScriptCmdMaskWindow(u8 *script) {
  if (*(u8 **)(script + 0x124)) {
    u8 *command = (u8 *)&gScriptCommand;
    int x = 0, y = 0;
    ReadScriptS32(script, &x, command + 4);
    ReadScriptS32(script, &y, command + 12);
    SelectMaskWindow(*(u8 **)(script + 0x124), x, y);
  }
  return 1;
}
