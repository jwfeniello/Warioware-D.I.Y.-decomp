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

extern "C" void ov005_021f6414_usa_LoadTransferRecordPayload(u8 *s) {
  int size = 0;
  void *data = target_02202904(s, 0, &size);
  int expected = 0, offset = 0;
  switch (*(int *)target_021a2b90->list) {
  case 2:
    expected = 65536;
    break;
  case 0:
    expected = 65536;
    break;
  case 1:
    expected = 0x111f4;
    offset = 0x11f4;
    break;
  }
  if (expected == *(int *)((u8 *)target_021a2b90 + 0x1e54))
    target_02203508(s, data, size, offset);
  else
    target_022034c8(s, data, size, offset);
  *(CB *)(s + 0x2588) = target_02205fa0[0];
}
