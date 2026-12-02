#include "src/guided_codegen/usa/script_command.h"

extern "C" int main_02049f64_usa_BranchOnSlotState(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  int slot = 0;
  u8 active = 0;
  u8 label = 0;
  target_0204ce94(script, &slot, command + 4);
  target_0204c52c(script, &active, command + 12);
  target_0204c6d4(script, &label, command + 20);
  // The cartridge checks both bounds with a conjunction here.
  if (slot < 0 && slot >= 5)
    return 0;
  if (label != 255) {
    if ((active && *(u8 **)(script + slot * 8 + 0x128)) ||
        (!active && !*(u8 **)(script + slot * 8 + 0x128))) {
      target_02034f04(target_021cc990, label, 0);
      return 0;
    }
  }
  return 1;
}
