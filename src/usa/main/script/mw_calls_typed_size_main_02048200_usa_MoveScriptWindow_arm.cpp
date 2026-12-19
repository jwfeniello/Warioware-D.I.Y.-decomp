/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMoveMask main_02048200_usa_MoveScriptWindow
#define ScriptMoveControl target_0204c618
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
int ScriptMoveControl(u8 *, u8 *), IsAnimationFinished(u8 *);
}

extern "C" int ScriptCmdMoveMask(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  if (!script[0xd5]) {
    if (ScriptMoveControl(script, (*(u8 **)(script + 0x124)))) {
      script[0xd5] = 1;
    } else
      return 1;
  }
  if (!IsAnimationFinished((*(u8 **)(script + 0x124)) + 0x24))
    return 0;
  script[0xd5] = 0;
  return 0;
}
