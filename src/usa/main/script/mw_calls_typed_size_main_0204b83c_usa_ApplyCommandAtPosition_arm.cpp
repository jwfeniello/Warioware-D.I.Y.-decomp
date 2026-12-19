/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPulseControl main_0204b83c_usa_ApplyCommandAtPosition
#define ReadScriptS16 target_0204c84c
#define SetControlVisibility target_0200ea20
#define ReadScriptS8 target_0204d2f8
#define SetSpritePulse target_0200fab4
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
void ReadScriptS16(u8 *, short *, const u8 *),
    ReadScriptS8(u8 *, signed char *, const u8 *),
    SetControlVisibility(u8 *, int), SetSpritePulse(u8 *, int, int);
}

extern "C" int ScriptCmdPulseControl(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 mode = 0;
  short x = 0;
  short y = 0;
  signed char value = 0;
  ReadScriptS16(script, &x, command + 4);
  ReadScriptS16(script, &y, command + 12);
  ReadScriptBoolean(script, &mode, command + 20);
  ReadScriptS8(script, &value, command + 28);
  SetControlVisibility(script, 0);
  u8 *owner = *(u8 **)(script + 8);
  typedef u8 *(*Find)(u8 *, int, int);
  u8 *object = (*(Find **)owner)[15](owner, x, y);
  SetControlVisibility(script, 1);
  if (object)
    SetSpritePulse(object, mode, value);
  return 1;
}
