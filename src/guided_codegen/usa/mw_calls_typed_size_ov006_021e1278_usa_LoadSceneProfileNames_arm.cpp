#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void target_02012198(u8 *, int, int, int, int), target_020060b8(u8 *, int),
    target_020183dc(u8 *), target_02017b9c(u8 *);
}
extern "C" u8 target_021a2d24[];

extern "C" void ov006_021e1278_usa_LoadSceneProfileNames(u8 *s) {
  {
    u8 *input = target_021a2d24 + 59;
    if (input) {
      for (int i = 0; i < 19; i++) {
        s[0x10b60 + i] = *input++;
      }
    }
  }
  {
    u8 *input = target_021a2d24 + 40;
    if (input) {
      for (int i = 0; i < 19; i++) {
        s[0x10b73 + i] = *input++;
      }
    }
  }
  s[0x11be0] = (*(int *)(target_021a4d24 + 0xb2c) & 1) ? 1 : 0;
}
