/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdTouchFlag main_02049104_usa_SetScriptFlag
#define gTouchInput target_020c97d8
#define gScriptOperands target_021cc99c
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 gScriptOperands[], gTouchInput[];
}

extern "C" int ScriptCmdTouchFlag(u8 *script) {
  u8 enabled = 0;
  ReadScriptBoolean(script, &enabled, gScriptOperands);
  if (enabled)
    gTouchInput[0x812] = 1;
  else
    gTouchInput[0x812] = 0;
  return 1;
}
