/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptMoveControl main_0204c618_usa_ApplyScriptObjectPosition
#define MoveDisplayObjectTo target_0200f084
#define PlaceDisplayObject target_0200ef44
#define ReadScriptS16 target_0204c84c
#define gScriptCommand target_021cc998
#define ReadScriptU16 target_0204c790
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "wwdiy/script_commands.h"

extern "C" {
void MoveDisplayObjectTo(void *control, int x, int y, int frames, int curve);
void PlaceDisplayObject(void *control, int x, int y);
}

/* Starts the move of a control by the current command's operands x, y, frames,
 * curve. Returns 1 while it has to be waited for, 0 when it was put there at
 * once (no frames) or there is no control. */
extern "C" int ScriptMoveControl(EventProc *proc, void *control) {
  if (control) {
    u8 *command = (u8 *)&gScriptCommand;
    short x = 0, y = 0;
    unsigned short frames = 0;
    u8 curve = 0;
    ReadScriptS16(proc, &x, SCRIPT_OPERAND(command, 0));
    ReadScriptS16(proc, &y, SCRIPT_OPERAND(command, 1));
    ReadScriptU16(proc, &frames, SCRIPT_OPERAND(command, 2));
    ReadScriptU8(proc, &curve, SCRIPT_OPERAND(command, 3));
    if (frames) {
      MoveDisplayObjectTo(control, x, y, frames, curve);
      return 1;
    }
    PlaceDisplayObject(control, x, y);
    return 0;
  }
  return 0;
}
