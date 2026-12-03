#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 spare : 7, hidden : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void target_0200ea20(u8 *, int);
void target_0200ee5c(u8 *, int, MemberCallbackRecord);
}

extern "C" void
ov002_021e9ab0_usa_ResetWidgetCallbacks(void *, u8 *widget, int active,
                                        MemberCallbackRecord callback) {
  if (active)
    target_0200ea20(widget, 1);
  ((Flags *)(widget + 32))->hidden = !active;
  *(MemberCallbackRecord *)(widget + 172) = target_020bfc00;
  *(MemberCallbackRecord *)(widget + 180) = target_020bfc00;
  target_0200ee5c(widget, active, callback);
}
