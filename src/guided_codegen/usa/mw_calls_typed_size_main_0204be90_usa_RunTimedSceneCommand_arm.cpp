#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c2828[];
void target_021ed090(u8 *, int, int);
}

extern "C" int main_0204be90_usa_RunTimedSceneCommand(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 option = 0;
  u8 immediate = 0;
  target_0204c6d4(script, &option, command + 4);
  target_0204c52c(script, &immediate, command + 12);
  if (!script[0xd5]) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c2828, -1);
    if (object) {
      target_021ed090(object, option, immediate);
      *(int *)(script + 12) = 0;
      script[0xd5] = 1;
      return 0;
    }
  }
  if (!immediate && *(int *)(script + 12) < 0x3c000)
    return 0;
  script[0xd5] = 0;
  return 0;
}
