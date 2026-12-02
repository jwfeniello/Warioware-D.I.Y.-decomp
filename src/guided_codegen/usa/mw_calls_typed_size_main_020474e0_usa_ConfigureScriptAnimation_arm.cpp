#include "src/guided_codegen/usa/script_command.h"
extern "C" {
void target_02012198(u8 *, int, int, int, int);
}

extern "C" int main_020474e0_usa_ConfigureScriptAnimation(u8 *script) {
  script[0xd5] = 1;
  u8 *sprite = *(u8 **)(script + 0x118);
  if (sprite && *(int *)(sprite + 0xcc))
    return 0;
  if (sprite) {
    u8 *command = (u8 *)&target_021cc998;
    u8 forward = 1;
    u8 repeat = 1;
    int first = 0;
    int last = 1;
    target_0204c52c(script, &forward, command + 4);
    target_0204ce94(script, &first, command + 12);
    target_0204ce94(script, &last, command + 20);
    target_0204c52c(script, &repeat, command + 28);
    target_02012198(*(u8 **)(script + 0x118), forward ? 1 : 2, first, last,
                    repeat);
  }
  script[0xd5] = 0;
  return 0;
}
