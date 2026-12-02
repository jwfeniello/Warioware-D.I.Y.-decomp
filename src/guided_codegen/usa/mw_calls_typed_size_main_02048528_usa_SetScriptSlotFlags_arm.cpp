#include "src/guided_codegen/usa/script_command.h"
struct SlotFlags {
  u8 a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, reserved : 2;
};

extern "C" int main_02048528_usa_SetScriptSlotFlags(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  u8 c = 0, b = 0, d = 0, e = 0, f = 0;
  target_0204ce94(script, &slot, command + 4);
  target_0204c52c(script, &c, command + 12);
  target_0204c52c(script, &b, command + 20);
  target_0204c52c(script, &d, command + 28);
  target_0204c52c(script, &e, command + 36);
  target_0204c52c(script, &f, command + 44);
  if (slot < 0 || slot >= 4)
    return 1;
  if (*(u8 **)(script + slot * 8 + 0x128)) {
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).c = c;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).b = b;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).d = d;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).e = e;
    (*(SlotFlags *)((script + 0x12d) + slot * 8)).f = f;
  }
  return 1;
}
