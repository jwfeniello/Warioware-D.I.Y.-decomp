#include "src/guided_codegen/usa/script_command.h"
extern "C" {
short target_0204c84c(u8 *, short *, const void *);
unsigned short target_0204c790(u8 *, unsigned short *, const void *);
void target_0200f084(u8 *, int, int, int, int), target_0200ef44(u8 *, int, int);
}
extern "C" {
int target_02044cf8(u8 *, int, int, int, int), target_02047940(u8 *);
}
static inline void setPair(u8 *window, unsigned short a, unsigned short b) {
  *(unsigned short *)(window + 0x1a) = a;
  *(unsigned short *)(window + 0x1c) = b;
}

extern "C" int main_02048130_usa_SetScriptWindowParameters(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  u8 *command = (u8 *)&target_021cc998;
  unsigned short first = 0, second = 0, ticks = 0;
  u8 mode = 0;
  target_0204c790(script, &first, command + 4);
  target_0204c790(script, &second, command + 12);
  target_0204c790(script, &ticks, command + 20);
  target_0204c6d4(script, &mode, command + 28);
  if (mode < 5)
    (*(u8 **)(script + 0x124))[0xca] = mode;
  else if (!ticks)
    (*(u8 **)(script + 0x124))[0xca] = 3;
  else
    (*(u8 **)(script + 0x124))[0xca] = 1;
  setPair((*(u8 **)(script + 0x124)), first, second);
  *(unsigned short *)((*(u8 **)(script + 0x124)) + 0xcc) = ticks;
  return 1;
}
