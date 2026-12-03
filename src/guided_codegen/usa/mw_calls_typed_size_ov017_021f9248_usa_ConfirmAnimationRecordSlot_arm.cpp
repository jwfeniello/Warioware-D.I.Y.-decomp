#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205524[];
extern u8 *target_021cb850;
extern int target_021a2c64;
int target_02031458(u8 *, int, int), target_02031408(u8 *, int);
unsigned target_0203127c(u8 *, int), target_0203135c(u8 *);
void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_021f944c(u8 *);
}

static inline int hasCapacity(u8 *data, int slot) {
  unsigned count = target_0203127c(data, slot);
  return count <= target_0203135c(data);
}

extern "C" void ov017_021f9248_usa_ConfirmAnimationRecordSlot(u8 *s,
                                                              u8 *widget) {
  u8 **const model = &target_021cb850;
  if (!target_02031458(*model, target_021a2c64, *(int *)(s + 0xfbd0)) &&
      !hasCapacity(*model, target_021a2c64)) {
    target_02005ba4(s + 0x2668, 3);
    target_02038ab8(s, 0x100001, s + 0x2604, 512);
    MemberCallbackRecord cb = target_02205524[81];
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, target_020bfc00, cb);
  } else if (target_02031408(*model, target_021a2c64) == 1 &&
             target_02031458(*model, target_021a2c64, *(int *)(s + 0xfbd0))) {
    target_02037bd4(s, widget, 0, 1, 0);
    int msg = target_0200c3cc(target_021a2760, 0x100006);
    target_020388fc(s, s + 0x2604, msg, 512, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_02205524[80];
    cb.encodedThisAdjustment -= 112;
    target_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                    target_020bfc00);
  } else {
    target_02037bd4(s, widget, 0, 1, 0);
    target_021f944c(s);
  }
}
