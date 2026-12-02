#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c27c8[];
int target_021ebf30(u8 *, int, int);
}

extern "C" int main_0204a338_usa_BranchOnSceneSelection(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 enabled = 1;
  u8 expected = 0;
  u8 option = 0;
  u8 label = 0;
  target_0204c6d4(script, &option, command + 4);
  target_0204c52c(script, &enabled, command + 12);
  target_0204c52c(script, &expected, command + 20);
  target_0204c6d4(script, &label, command + 28);
  if (label != 255) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27c8, -1);
    if (object && expected == target_021ebf30(object, option, enabled)) {
      target_02034f04(target_021cc990, label, 0);
      return 0;
    }
  }
  return 1;
}
