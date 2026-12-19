/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptMoveControl main_0204c618_usa_ApplyScriptObjectPosition
#define ReadScriptS16 target_0204c84c
#define ReadScriptU16 target_0204c790
#define MoveDisplayObjectTo target_0200f084
#define PlaceDisplayObject target_0200ef44
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
short ReadScriptS16(u8 *, short *, const void *);
unsigned short ReadScriptU16(u8 *, unsigned short *, const void *);
void MoveDisplayObjectTo(u8 *, int, int, int, int), PlaceDisplayObject(u8 *, int, int);
}

extern "C" int ScriptMoveControl(u8 *script,
                                                           u8 *object) {
  if (object) {
    u8 *command = (u8 *)&gScriptCommand;
    short x = 0, y = 0;
    unsigned short duration = 0;
    u8 mode = 0;
    ReadScriptS16(script, &x, command + 4);
    ReadScriptS16(script, &y, command + 12);
    ReadScriptU16(script, &duration, command + 20);
    ReadScriptU8(script, &mode, command + 28);
    if (duration) {
      MoveDisplayObjectTo(object, x, y, duration, mode);
      return 1;
    }
    PlaceDisplayObject(object, x, y);
    return 0;
  }
  return 0;
}
