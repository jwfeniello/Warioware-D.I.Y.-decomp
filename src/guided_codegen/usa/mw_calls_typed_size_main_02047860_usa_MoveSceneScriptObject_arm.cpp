/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveSceneScriptObject main_02047860_usa_MoveSceneScriptObject
#define ResolveScriptVariableOperandS16 target_0204c84c
#define ResolveScriptVariableOperandU16 target_0204c790
#define MoveSceneObjectAndGuide target_02044cf8
#define IsAnimationFinished target_02047940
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
extern "C" {
int MoveSceneObjectAndGuide(u8 *, int, int, int, int), IsAnimationFinished(u8 *);
}

extern "C" int MoveSceneScriptObject(u8 *script) {
  if (!(*(u8 **)(script + 0x11c)))
    return 1;
  if (!script[0xd5]) {
    u8 *command = (u8 *)&target_021cc998;
    short x = 0, y = 0;
    unsigned short duration = 0;
    u8 mode = 0;
    ResolveScriptVariableOperandS16(script, &x, command + 4);
    ResolveScriptVariableOperandS16(script, &y, command + 12);
    ResolveScriptVariableOperandU16(script, &duration, command + 20);
    ResolveScriptVariableOperandU8(script, &mode, command + 28);
    if (MoveSceneObjectAndGuide((*(u8 **)(script + 0x11c)), x, y, duration, mode)) {
      script[0xd5] = 1;
      return 0;
    }
    return 1;
  }
  if (*(int *)((*(u8 **)(script + 0x11c)) + 0x1cc) > 0 &&
      !IsAnimationFinished((*(u8 **)(script + 0x11c)) + 0x1cc))
    return 0;
  script[0xd5] = 0;
  return 0;
}
