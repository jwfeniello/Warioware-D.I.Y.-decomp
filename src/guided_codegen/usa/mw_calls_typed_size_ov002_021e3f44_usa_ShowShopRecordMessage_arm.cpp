#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2cc4, target_021a2c04;
extern u8 target_021a5d24[];
int target_021e97a4(u8 *, int), target_021de4e0(int), target_0202da58(u8 *);
void target_020402d4(u8 *);
}

extern "C" void ov002_021e3f44_usa_ShowShopRecordMessage(u8 *s, u8 *w) {
  target_02037bd4(s, w, 0, 1, 0);
  int base = (u8 *)target_021a5d24 != 0 && target_0202da58(target_021a5d24)
                 ? 0x50061
                 : 0x5005d;
  int slot = target_021a2c04;
  target_020402d4(s + 0x18128);
  int msg = target_0200c3cc(target_021a2760, slot + base);
  target_020388fc(s, s + 0x273c, msg, 768, 1, 11, 12, 20);
  MemberCallbackRecord cb = target_021ef7c0[37];
  cb.encodedThisAdjustment -= 112;
  target_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
