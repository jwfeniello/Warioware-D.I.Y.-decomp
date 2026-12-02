#include "src/guided_codegen/usa/script_command.h"
extern "C" {
short target_0204c84c(u8 *, short *, const void *);
unsigned short target_0204c790(u8 *, unsigned short *, const void *);
void target_0200f084(u8 *, int, int, int, int), target_0200ef44(u8 *, int, int);
}

extern "C" int main_0204c618_usa_ApplyScriptObjectPosition(u8 *script,
                                                           u8 *object) {
  if (object) {
    u8 *command = (u8 *)&target_021cc998;
    short x = 0, y = 0;
    unsigned short duration = 0;
    u8 mode = 0;
    target_0204c84c(script, &x, command + 4);
    target_0204c84c(script, &y, command + 12);
    target_0204c790(script, &duration, command + 20);
    target_0204c6d4(script, &mode, command + 28);
    if (duration) {
      target_0200f084(object, x, y, duration, mode);
      return 1;
    }
    target_0200ef44(object, x, y);
    return 0;
  }
  return 0;
}
