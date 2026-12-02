#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c97d8[];
extern int target_020c975c[];
int target_020059d8(u8 *), target_020059e0(u8 *);
}

extern "C" int main_020475ac_usa_WaitForScriptConditions(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  if (!script[0xd5])
    *(int *)(script + 12) = 0;
  script[0xd5] = 1;
  u8 result = 0, press = 0, release = 0, animation = 0;
  int frames = 0;
  target_0204c52c(script, &result, command + 4);
  target_0204c52c(script, &press, command + 12);
  target_0204c52c(script, &release, command + 20);
  target_0204c52c(script, &animation, command + 28);
  target_0204ce94(script, &frames, command + 36);
  if (press && !target_020059d8(target_020c97d8) && !(target_020c975c[1] & 1))
    return 0;
  if (release && !target_020059e0(target_020c97d8))
    return 0;
  if (animation && *(u8 **)(script + 0x118) &&
      *(int *)(*(u8 **)(script + 0x118) + 0xcc))
    return 0;
  if (*(int *)(script + 12) >= (frames << 12)) {
    script[0xd5] = 0;
    return result;
  }
  return 0;
}
