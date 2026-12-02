#include "src/guided_codegen/usa/script_command.h"

extern "C" u8 target_020c27f8[];
extern "C" int target_021f58e4(u8 *);

extern "C" int main_0204a1ec_usa_BranchOnSceneValue(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 expected = 0, label = 0;
  target_0204c52c(script, &expected, command + 4);
  target_0204c6d4(script, &label, command + 12);
  if (label != 255) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27f8, -1);
    if (object && expected == target_021f58e4(object)) {
      target_02034f04(target_021cc990, label, 0);
      return 0;
    }
  }
  return 1;
}
