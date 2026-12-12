/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScriptWindowParameters main_02048130_usa_SetScriptWindowParameters
#define ResolveScriptVariableOperandU16 target_0204c790
#define ResolveScriptVariableOperandS16 target_0204c84c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlPositionAndRefresh target_0200ef44
#define MoveSceneObjectAndGuide target_02044cf8
#define IsAnimationFinished target_02047940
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
static inline void setPair(u8 *window, unsigned short a, unsigned short b) {
  *(unsigned short *)(window + 0x1a) = a;
  *(unsigned short *)(window + 0x1c) = b;
}

extern "C" int SetScriptWindowParameters(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  u8 *command = (u8 *)&target_021cc998;
  unsigned short first = 0, second = 0, ticks = 0;
  u8 mode = 0;
  ResolveScriptVariableOperandU16(script, &first, command + 4);
  ResolveScriptVariableOperandU16(script, &second, command + 12);
  ResolveScriptVariableOperandU16(script, &ticks, command + 20);
  ResolveScriptVariableOperandU8(script, &mode, command + 28);
  if (mode < 5)
    (*(u8 **)(script + 0x124))[0xca] = mode;
  else if (!ticks)
    (*(u8 **)(script + 0x124))[0xca] = 3;
  else
    (*(u8 **)(script + 0x124))[0xca] = 1;
  setPair((*(u8 **)(script + 0x124)), first, second);
  *(unsigned short *)((*(u8 **)(script + 0x124)) + 0xcc) = ticks;
  return 1;
}
