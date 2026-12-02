#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c2810[];
void target_0204f318(u8 *, int, int, int);
}

extern "C" int main_0204b790_usa_SetSceneScriptParameters(u8 *script) {
  u8 *command;
  u8 *object = *(u8 **)(script + 8);
  if (object)
    object = target_020b6384(object, target_020c0544, target_020c2810, -1);
  if (object) {
    command = (u8 *)&target_021cc998;
    u8 enabled = 1, first = 0, second = 0;
    target_0204c52c(script, &enabled, command + 4);
    target_0204c6d4(script, &first, command + 12);
    target_0204c6d4(script, &second, command + 20);
    target_0204f318(object, enabled, first, second);
  }
  return 1;
}
