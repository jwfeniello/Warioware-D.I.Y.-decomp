/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdStagePicture main_0204b790_usa_SetSceneScriptParameters
#define gTypeInfoCEvent target_020c2810
#define ShowEventPicture target_0204f318
#define ReadScriptU8 target_0204c6d4
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 gTypeInfoCEvent[];
void ShowEventPicture(u8 *, int, int, int);
}

extern "C" int ScriptCmdStagePicture(u8 *script) {
  u8 *command;
  u8 *object = *(u8 **)(script + 8);
  if (object)
    object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCEvent, -1);
  if (object) {
    command = (u8 *)&gScriptCommand;
    u8 enabled = 1, first = 0, second = 0;
    ReadScriptBoolean(script, &enabled, command + 4);
    ReadScriptU8(script, &first, command + 12);
    ReadScriptU8(script, &second, command + 20);
    ShowEventPicture(object, enabled, first, second);
  }
  return 1;
}
