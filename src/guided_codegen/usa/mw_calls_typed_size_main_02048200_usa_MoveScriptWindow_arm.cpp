#include "src/guided_codegen/usa/script_command.h"
extern "C" {
int target_0204c618(u8 *, u8 *), target_02047940(u8 *);
}

extern "C" int main_02048200_usa_MoveScriptWindow(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  if (!script[0xd5]) {
    if (target_0204c618(script, (*(u8 **)(script + 0x124)))) {
      script[0xd5] = 1;
    } else
      return 1;
  }
  if (!target_02047940((*(u8 **)(script + 0x124)) + 0x24))
    return 0;
  script[0xd5] = 0;
  return 0;
}
