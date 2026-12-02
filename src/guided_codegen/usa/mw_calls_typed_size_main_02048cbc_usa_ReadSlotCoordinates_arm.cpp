#include "src/guided_codegen/usa/script_command.h"

extern "C" int main_02048cbc_usa_ReadSlotCoordinates(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  u8 x = 0;
  u8 y = 0;
  target_0204ce94(script, &slot, command + 4);
  target_0204c6d4(script, &x, command + 12);
  target_0204c6d4(script, &y, command + 20);
  if (slot < 0 || slot >= 5)
    return 1;
  if (*(u8 **)(script + slot * 8 + 0x128)) {
    if (x < 8) {
      ScriptValue *var = target_02048db8(target_021cc990, x);
      if (var) {
        var->kind = 2;
        var->data.half = *(short *)(*(u8 **)(script + slot * 8 + 0x128) + 16);
      }
    }
    if (y < 8) {
      ScriptValue *var = target_02048db8(target_021cc990, y);
      if (var) {
        var->kind = 2;
        var->data.half = *(short *)(*(u8 **)(script + slot * 8 + 0x128) + 18);
      }
    }
  }
  return 1;
}
