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
int target_021f5b68(u8 *, int);
void *target_02202904(u8 *, int, int *);
void target_02203508(u8 *, void *, int, int),
    target_022034c8(u8 *, void *, int, int);
extern CB target_02205fa0[];
}

extern "C" void ov005_021f5b2c_usa_SelectTransferRecordIndex(u8 *s, int index) {
  *(int *)(target_021a2b90->list + 0x20) = index;
  int selected = *(int *)(target_021a2b90->list + 0x20);
  if (selected < 0)
    *(int *)(target_021a2b90->list + 0x24) = -1;
  else {
    u8 *p = target_021a2b90->list;
    *(int *)(p + 0x24) = target_021f5b68(s, selected);
  }
}
