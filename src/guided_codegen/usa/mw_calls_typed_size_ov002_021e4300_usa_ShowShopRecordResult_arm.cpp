#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2cc4, target_021a2c04;
extern u8 target_021a5d24[];
int target_021e97a4(u8 *, int), target_021de4e0(int), target_0202da58(u8 *);
void target_020402d4(u8 *);
}
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
int target_02040060(u8 *), target_02040038(u8 *);
u8 *target_020b6384(u8 *, u8 *, u8 *, int);
void target_02011960(u8 *, int, int), target_02005ba4(u8 *, int),
    target_021e4448(u8 *, u8 *);
}

extern "C" void ov002_021e4300_usa_ShowShopRecordResult(u8 *s, u8 *widget) {
  if (target_02040060(s + 0x18128))
    return;
  u8 *cast = widget;
  if (widget)
    cast = target_020b6384(widget, target_020c0544, target_020c0588, -1);
  target_02011960(cast, 0, 1);
  if (target_02040038(s + 0x18128)) {
    target_02005ba4(s + 0x120, 7);
    int msg = target_0200c3cc(target_021a2760, target_021a2c04 + 0x50065);
    target_020388fc(s, s + 0x273c, msg, 768, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_021ef7c0[35];
    cb.encodedThisAdjustment -= 112;
    target_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                    target_020bfc00);
  } else {
    target_021e4448(s, widget);
  }
}
