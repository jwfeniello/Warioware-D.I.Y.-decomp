#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(u8 *);
}

extern "C" int main_020495b0_usa_ReadTouchSampleToScriptVariables(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 x = 0, y = 0, pressed = 0;
  target_0204c6d4(script, &x, command + 4);
  target_0204c6d4(script, &y, command + 12);
  target_0204c6d4(script, &pressed, command + 20);
  if (x < 8) {
    ScriptValue *out = target_02048db8(target_021cc990, x);
    if (out) {
      out->kind = 2;
      out->data.half = target_020059b4(target_020c97d8)[0];
    }
  }
  if (y < 8) {
    ScriptValue *out = target_02048db8(target_021cc990, y);
    if (out) {
      out->kind = 2;
      out->data.half = target_020059b4(target_020c97d8)[1];
    }
  }
  if (pressed < 8) {
    ScriptValue *out = target_02048db8(target_021cc990, pressed);
    if (out) {
      out->kind = 4;
      out->data.byte = target_020059b4(target_020c97d8)[2] != 0;
    }
  }
  return 1;
}
