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
struct W {
  u8 pad[0x164];
  unsigned short lower : 10, priority : 2, upper : 4;
  u8 end[10];
};
static inline void setWidgetPriority(W *w, int value) {
  w->priority = (u8)value;
}

extern "C" void ov005_021f3acc_usa_SetTransferWidgetPriorities(u8 *s,
                                                               int level) {
  u8 *fieldBase = s + 0x11bcc;
  for (int i = 0; i < 2; ++i)
    setWidgetPriority(&((W *)(fieldBase))[i + 2], level);
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      setWidgetPriority(&((W(*)[2])(s + 0x13f24))[i][j], level);
  setWidgetPriority(&((W *)(fieldBase))[5], level);
  setWidgetPriority(&((W *)(s + 0x27ec0))[2], level);
  for (int i = 10; i <= 23; ++i)
    setWidgetPriority(&((W *)(fieldBase))[i], level);
}