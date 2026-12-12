/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveScriptPanel main_02047db4_usa_MoveScriptPanel
#define ApplyScriptObjectPosition target_0204c618
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
int ApplyScriptObjectPosition(u8 *, u8 *), IsAnimationFinished(u8 *);
}

extern "C" int MoveScriptPanel(u8 *script) {
  if (!(*(u8 **)(script + 0x120)))
    return 1;
  if (!script[0xd5]) {
    if (ApplyScriptObjectPosition(script, (*(u8 **)(script + 0x120)))) {
      script[0xd5] = 1;
      *(int *)((*(u8 **)(script + 0x120)) + 0xf4) = 0;
    } else
      return 1;
  }
  if (!IsAnimationFinished((*(u8 **)(script + 0x120)) + 0x24))
    return 0;
  script[0xd5] = 0;
  *(int *)((*(u8 **)(script + 0x120)) + 0xf4) = 1;
  return 0;
}
