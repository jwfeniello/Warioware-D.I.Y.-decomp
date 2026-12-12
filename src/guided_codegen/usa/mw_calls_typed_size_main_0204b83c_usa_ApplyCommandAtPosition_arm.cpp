/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyCommandAtPosition main_0204b83c_usa_ApplyCommandAtPosition
#define ResolveScriptVariableOperandS16 target_0204c84c
#define SetControlVisibility target_0200ea20
#define ResolveScriptVariableOperandS8 target_0204d2f8
#define ConfigureWidgetPriority target_0200fab4
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void ResolveScriptVariableOperandS16(u8 *, short *, const u8 *),
    ResolveScriptVariableOperandS8(u8 *, signed char *, const u8 *),
    SetControlVisibility(u8 *, int), ConfigureWidgetPriority(u8 *, int, int);
}

extern "C" int ApplyCommandAtPosition(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 mode = 0;
  short x = 0;
  short y = 0;
  signed char value = 0;
  ResolveScriptVariableOperandS16(script, &x, command + 4);
  ResolveScriptVariableOperandS16(script, &y, command + 12);
  ReadScriptBoolean(script, &mode, command + 20);
  ResolveScriptVariableOperandS8(script, &value, command + 28);
  SetControlVisibility(script, 0);
  u8 *owner = *(u8 **)(script + 8);
  typedef u8 *(*Find)(u8 *, int, int);
  u8 *object = (*(Find **)owner)[15](owner, x, y);
  SetControlVisibility(script, 1);
  if (object)
    ConfigureWidgetPriority(object, mode, value);
  return 1;
}
