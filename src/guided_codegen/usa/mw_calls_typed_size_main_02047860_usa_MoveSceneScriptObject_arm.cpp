#include "src/guided_codegen/usa/script_command.h"
extern "C" {
short target_0204c84c(u8 *, short *, const void *);
unsigned short target_0204c790(u8 *, unsigned short *, const void *);
void target_0200f084(u8 *, int, int, int, int), target_0200ef44(u8 *, int, int);
}
extern "C" {
int target_02044cf8(u8 *, int, int, int, int), target_02047940(u8 *);
}

extern "C" int main_02047860_usa_MoveSceneScriptObject(u8 *script) {
  if (!(*(u8 **)(script + 0x11c)))
    return 1;
  if (!script[0xd5]) {
    u8 *command = (u8 *)&target_021cc998;
    short x = 0, y = 0;
    unsigned short duration = 0;
    u8 mode = 0;
    target_0204c84c(script, &x, command + 4);
    target_0204c84c(script, &y, command + 12);
    target_0204c790(script, &duration, command + 20);
    target_0204c6d4(script, &mode, command + 28);
    if (target_02044cf8((*(u8 **)(script + 0x11c)), x, y, duration, mode)) {
      script[0xd5] = 1;
      return 0;
    }
    return 1;
  }
  if (*(int *)((*(u8 **)(script + 0x11c)) + 0x1cc) > 0 &&
      !target_02047940((*(u8 **)(script + 0x11c)) + 0x1cc))
    return 0;
  script[0xd5] = 0;
  return 0;
}
