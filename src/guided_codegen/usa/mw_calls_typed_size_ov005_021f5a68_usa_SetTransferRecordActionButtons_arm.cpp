#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Store {
  u8 pad[0xf64];
  u8 list[0xb10];
};
extern "C" {
extern Store *target_021a2b90;
extern CB target_02204fa0[];
void target_02201a5c(u8 *, void *, int, int), target_0200aa2c(void *, short),
    target_021f5544(u8 *, int, CB), target_0200ea20(void *, int),
    target_022025a8(u8 *, int), target_022026f8(u8 *, void *, int),
    target_021f5a68(u8 *, int);
}
extern "C" {
int target_021f5b68(u8 *, int), target_021f5cd0(u8 *, int);
void target_0220185c(u8 *, int, int, int);
}

extern "C" void ov005_021f5a68_usa_SetTransferRecordActionButtons(u8 *s,
                                                                  int enabled) {
  int index = *(int *)(target_021a2b90->list + 0x20);
  int exists = index >= 0;
  int locked = 0;
  if (exists)
    locked = target_021f5cd0(s, target_021f5b68(s, index));
  target_0220185c(s, 15, enabled, 0);
  target_0220185c(s, 16, enabled && exists && !locked, 0);
  if (*(int *)target_021a2b90->list == 1)
    target_0220185c(s, 17, enabled && exists, 0);
}
