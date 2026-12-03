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
extern "C" void target_021f3d1c(u8 *, int, int, int);

extern "C" void ov005_021f38dc_usa_SelectTransferRecordFilter(u8 *s, void *w) {
  u8 *p = target_021a2b90->list;
  int old = *(int *)(p + 0x30);
  for (int i = 0; i < 2; ++i) {
    if (w == &((Widget *)(s + 0x11eac))[i]) {
      *(int *)(p + 0x30) = i;
      break;
    }
  }
  if (w && old == *(int *)(p + 0x30))
    return;
  for (int i = 0; i < 2; ++i)
    target_02201a5c(s, &((Widget *)(s + 0x11eac))[i], 0, 1);
  if (w) {
    target_02201a5c(s, w, 1, 1);
    int mode = *(int *)(p + 0);
    *(int *)(p + 0) = 3;
    target_021f3d1c(s, mode, 0, 1);
  }
}
