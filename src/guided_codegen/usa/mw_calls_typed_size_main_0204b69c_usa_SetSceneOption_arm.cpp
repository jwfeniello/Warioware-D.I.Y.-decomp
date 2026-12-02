#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c27f8[], target_020c27c8[];
void target_021f5bf0(u8 *, int), target_021ebf10(u8 *, int);
}

extern "C" int main_0204b69c_usa_SetSceneOption(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 value = 0;
  u8 first = 0;
  u8 second = 0;
  target_0204c52c(script, &value, command + 4);
  target_0204c52c(script, &first, command + 12);
  target_0204c52c(script, &second, command + 20);
  u8 *object = *(u8 **)(script + 8);
  if (object)
    object = target_020b6384(object, target_020c0544, target_020c27f8, -1);
  if (object) {
    if (first)
      object[0x23e55] = value;
    else if (second)
      object[0x23e56] = value;
    else
      target_021f5bf0(object, value);
    return 1;
  }
  u8 *other = *(u8 **)(script + 8);
  if (other)
    other = target_020b6384(other, target_020c0544, target_020c27c8, -1);
  if (!other)
    return 1;
  target_021ebf10(other, value);
  return 1;
}
