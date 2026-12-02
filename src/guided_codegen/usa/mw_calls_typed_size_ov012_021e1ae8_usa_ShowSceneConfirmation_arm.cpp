#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
void target_021e2c54(u8 *, u8 *);
}

extern "C" void ov012_021e1ae8_usa_ShowSceneConfirmation(u8 *s, u8 *w) {
  target_02037bd4(s, w, 0, 1, 0);
  if (*(int *)(s + 0x1e81c) == 1)
    target_021e2c54(s, s + 0x112e4);
  int msg = target_0200c3cc(target_021a2760, 0xa0015);
  target_020388fc(s, s + 0x27e4, msg, 608, 1, 11, 12, 20);
  MemberCallbackRecord cb = target_021ecd00[120];
  cb.encodedThisAdjustment -= 112;
  target_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
