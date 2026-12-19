/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdShopSpeaker main_0204be90_usa_RunTimedSceneCommand
#define gTypeInfoCShop target_020c2828
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
#define ReadScriptBoolean target_0204c52c
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 gTypeInfoCShop[];
void target_021ed090(u8 *, int, int);
}

extern "C" int ScriptCmdShopSpeaker(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 option = 0;
  u8 immediate = 0;
  ReadScriptU8(script, &option, command + 4);
  ReadScriptBoolean(script, &immediate, command + 12);
  if (!script[0xd5]) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCShop, -1);
    if (object) {
      target_021ed090(object, option, immediate);
      *(int *)(script + 12) = 0;
      script[0xd5] = 1;
      return 0;
    }
  }
  if (!immediate && *(int *)(script + 12) < 0x3c000)
    return 0;
  script[0xd5] = 0;
  return 0;
}
