#include "src/guided_codegen/usa/script_command.h"
extern "C" {
int target_0204c618(u8 *, u8 *), target_02047940(u8 *);
}

extern "C" int main_02047db4_usa_MoveScriptPanel(u8 *script) {
  if (!(*(u8 **)(script + 0x120)))
    return 1;
  if (!script[0xd5]) {
    if (target_0204c618(script, (*(u8 **)(script + 0x120)))) {
      script[0xd5] = 1;
      *(int *)((*(u8 **)(script + 0x120)) + 0xf4) = 0;
    } else
      return 1;
  }
  if (!target_02047940((*(u8 **)(script + 0x120)) + 0x24))
    return 0;
  script[0xd5] = 0;
  *(int *)((*(u8 **)(script + 0x120)) + 0xf4) = 1;
  return 0;
}
