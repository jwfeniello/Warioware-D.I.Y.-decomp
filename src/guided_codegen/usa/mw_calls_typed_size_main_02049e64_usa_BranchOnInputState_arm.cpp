#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c97d8[];
int target_020059d8(u8 *), target_020059e0(u8 *);
unsigned short *target_020059b4(u8 *);
}

extern "C" int main_02049e64_usa_BranchOnInputState(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 mode = 0;
  u8 expected = 0;
  u8 label = 0;
  target_0204c52c(script, &mode, command + 4);
  target_0204c52c(script, &expected, command + 12);
  target_0204c6d4(script, &label, command + 20);
  if (label != 255) {
    if (mode) {
      if ((expected && target_020059d8(target_020c97d8)) ||
          (!expected && target_020059e0(target_020c97d8))) {
        target_02034f04(target_021cc990, label, 0);
        return 0;
      }
    } else if (expected == (target_020059b4(target_020c97d8)[2] != 0)) {
      target_02034f04(target_021cc990, label, 0);
      return 0;
    }
  }
  return 1;
}
