/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveScriptWindow main_02048200_usa_MoveScriptWindow
#define ApplyScriptObjectPosition target_0204c618
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
int ApplyScriptObjectPosition(u8 *, u8 *), IsAnimationFinished(u8 *);
}

extern "C" int MoveScriptWindow(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  if (!script[0xd5]) {
    if (ApplyScriptObjectPosition(script, (*(u8 **)(script + 0x124)))) {
      script[0xd5] = 1;
    } else
      return 1;
  }
  if (!IsAnimationFinished((*(u8 **)(script + 0x124)) + 0x24))
    return 0;
  script[0xd5] = 0;
  return 0;
}
