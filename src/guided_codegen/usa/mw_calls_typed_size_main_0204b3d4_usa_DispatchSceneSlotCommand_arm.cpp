#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c28cc[], target_020c27f8[], target_020c27c8[];
extern int target_020ba054[];
void target_0200136c(u8 *), target_021f593c(u8 *, int),
    target_021f5a00(u8 *, int, int, int), target_021ebe4c(u8 *, int),
    target_021f5b10(u8 *, int, int, int, int);
}

extern "C" int main_0204b3d4_usa_DispatchSceneSlotCommand(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 slot = 0, mode = 0, first = 0, second = 0;
  target_0204c6d4(script, &slot, command + 4);
  target_0204c6d4(script, &mode, command + 12);
  target_0204c6d4(script, &first, command + 20);
  target_0204c6d4(script, &second, command + 28);
  if (slot >= 3)
    return 1;
  if (mode >= 4)
    return 1;
  target_0200136c(target_020c28cc);
  switch (mode) {
  case 0: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27f8, -1);
    if (object)
      target_021f593c(object, target_020ba054[slot]);
    break;
  }
  case 1: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27f8, -1);
    if (object)
      target_021f5a00(object, target_020ba054[slot], first, second);
    break;
  }
  case 2: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27c8, -1);
    if (object)
      target_021ebe4c(object, target_020ba054[slot]);
    break;
  }
  case 3: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27f8, -1);
    if (object)
      target_021f5b10(object, target_020ba054[slot], first, second, 0);
    break;
  }
  }
  return 0;
}
