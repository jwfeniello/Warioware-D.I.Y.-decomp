/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTouchSampleToScriptVariables main_020495b0_usa_ReadTouchSampleToScriptVariables
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(u8 *);
}

extern "C" int ReadTouchSampleToScriptVariables(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 x = 0, y = 0, pressed = 0;
  ResolveScriptVariableOperandU8(script, &x, command + 4);
  ResolveScriptVariableOperandU8(script, &y, command + 12);
  ResolveScriptVariableOperandU8(script, &pressed, command + 20);
  if (x < 8) {
    ScriptValue *out = GetScriptVariableSlot(gTutorialScript, x);
    if (out) {
      out->kind = 2;
      out->data.half = GetTouchPosition(gTouchInput)[0];
    }
  }
  if (y < 8) {
    ScriptValue *out = GetScriptVariableSlot(gTutorialScript, y);
    if (out) {
      out->kind = 2;
      out->data.half = GetTouchPosition(gTouchInput)[1];
    }
  }
  if (pressed < 8) {
    ScriptValue *out = GetScriptVariableSlot(gTutorialScript, pressed);
    if (out) {
      out->kind = 4;
      out->data.byte = GetTouchPosition(gTouchInput)[2] != 0;
    }
  }
  return 1;
}
