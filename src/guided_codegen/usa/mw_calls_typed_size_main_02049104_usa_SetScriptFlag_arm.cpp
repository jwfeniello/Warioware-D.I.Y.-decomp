/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScriptFlag main_02049104_usa_SetScriptFlag
#define gTouchInput target_020c97d8
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_021cc99c[], gTouchInput[];
}

extern "C" int SetScriptFlag(u8 *script) {
  u8 enabled = 0;
  ReadScriptBoolean(script, &enabled, target_021cc99c);
  if (enabled)
    gTouchInput[0x812] = 1;
  else
    gTouchInput[0x812] = 0;
  return 1;
}
