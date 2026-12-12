/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyScriptObjectPosition main_0204c618_usa_ApplyScriptObjectPosition
#define ResolveScriptVariableOperandS16 target_0204c84c
#define ResolveScriptVariableOperandU16 target_0204c790
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlPositionAndRefresh target_0200ef44
#define ResolveScriptVariableOperandU8 target_0204c6d4
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
short ResolveScriptVariableOperandS16(u8 *, short *, const void *);
unsigned short ResolveScriptVariableOperandU16(u8 *, unsigned short *, const void *);
void MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), SetControlPositionAndRefresh(u8 *, int, int);
}

extern "C" int ApplyScriptObjectPosition(u8 *script,
                                                           u8 *object) {
  if (object) {
    u8 *command = (u8 *)&target_021cc998;
    short x = 0, y = 0;
    unsigned short duration = 0;
    u8 mode = 0;
    ResolveScriptVariableOperandS16(script, &x, command + 4);
    ResolveScriptVariableOperandS16(script, &y, command + 12);
    ResolveScriptVariableOperandU16(script, &duration, command + 20);
    ResolveScriptVariableOperandU8(script, &mode, command + 28);
    if (duration) {
      MoveWidgetToAbsolutePositionAlt(object, x, y, duration, mode);
      return 1;
    }
    SetControlPositionAndRefresh(object, x, y);
    return 0;
  }
  return 0;
}
