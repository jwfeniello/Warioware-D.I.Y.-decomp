#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
void target_0200d814(u8 *), target_02011960(u8 *, int, int);
}

extern "C" void ov027_021e1204_usa_RefreshSelectedItemHighlight(u8 *s) {
  for (int i = 0; i < (*(u8 **)(target_021cad24 + 0xb2c))[0x102]; i++) {
    u8 *widget = s + 0x59b0 + i * 368;
    target_0200d814(widget + 36);
    if (i == *(int *)(s + 0xd160))
      target_02011960(widget, 0, 1);
    else
      target_02011960(widget, 0, 0);
  }
}
