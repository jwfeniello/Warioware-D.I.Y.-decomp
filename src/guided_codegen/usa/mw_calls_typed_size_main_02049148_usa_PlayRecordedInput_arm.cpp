#include "src/guided_codegen/usa/script_command.h"
struct InputRecording {
  u8 *file;
  unsigned kind;
};
extern "C" {
extern u8 target_020c97d8[], target_020c28c4[];
extern InputRecording target_020b8470[];
void target_0200274c(void *), target_0200136c(u8 *),
    target_02005ae8(u8 *, void *, unsigned, int, int, int),
    target_0204d0bc(u8 *), target_02005b48(u8 *);
u8 *target_02001248(u8 *, int, unsigned *);
}
extern "C" int main_02049148_usa_PlayRecordedInput(u8 *script) {
  if (!script[0xd5]) {
    u8 *command = (u8 *)&target_021cc998;
    script[0xd5] = 1;
    int id = 0, x = 0, y = 0;
    target_0204ce94(script, &id, command + 4);
    target_0204ce94(script, &x, command + 12);
    target_0204ce94(script, &y, command + 20);
    if (id < 71) {
      if (*(u8 **)(script + 0x308)) {
        target_0200274c(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(unsigned *)(script + 0xe0) = 0;
      target_0200136c(target_020c28c4);
      *(u8 **)(script + 0x308) = target_02001248(target_020b8470[id].file, 0,
                                                 (unsigned *)(script + 0xe0));
      *(unsigned *)(script + 0xe0) >>= 3;
      script[0xdc] = target_020b8470[id].kind;
      target_02005ae8(target_020c97d8, *(u8 **)(script + 0x308),
                      *(unsigned *)(script + 0xe0), script[0xdc], x, y);
      if (((unsigned)script[0xe4] << 30) >> 31)
        target_0204d0bc(script);
    }
    return 0;
  }
  if (*(int *)(target_020c97d8 + 0x814) == 1) {
    script[0x21] &= ~1;
    return 0;
  }
  target_02005b48(target_020c97d8);
  if (*(u8 **)(script + 0x308)) {
    target_0200274c(*(u8 **)(script + 0x308));
    *(u8 **)(script + 0x308) = 0;
  }
  script[0xd5] = 0;
  return 0;
}
