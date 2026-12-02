#include "src/guided_codegen/usa/script_command.h"

extern "C" {
void target_02046830(u8 *, int, int);
}

extern "C" int main_020480cc_usa_SetWindowCoordinates(u8 *script) {
  if (*(u8 **)(script + 0x124)) {
    u8 *command = (u8 *)&target_021cc998;
    int x = 0, y = 0;
    target_0204ce94(script, &x, command + 4);
    target_0204ce94(script, &y, command + 12);
    target_02046830(*(u8 **)(script + 0x124), x, y);
  }
  return 1;
}
