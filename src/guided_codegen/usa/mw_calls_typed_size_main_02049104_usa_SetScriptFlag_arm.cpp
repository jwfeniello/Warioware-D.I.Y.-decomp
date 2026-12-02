#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_021cc99c[], target_020c97d8[];
}

extern "C" int main_02049104_usa_SetScriptFlag(u8 *script) {
  u8 enabled = 0;
  target_0204c52c(script, &enabled, target_021cc99c);
  if (enabled)
    target_020c97d8[0x812] = 1;
  else
    target_020c97d8[0x812] = 0;
  return 1;
}
