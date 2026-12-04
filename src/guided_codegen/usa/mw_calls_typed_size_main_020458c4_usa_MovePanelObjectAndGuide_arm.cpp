#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020c210c[];
int target_0200eeec(u8 *), target_0200c4b8(int, int, int, int, int);
void target_0200f084(u8 *, int, int, int, int), target_0200ef44(u8 *, int, int);
}

template <class A0, class A1, class A2, class A3, class A4>
inline void moveGuide(const A0 &widget, A1 x, const A2 &y, const A3 &duration,
                                const A4 &mode) {
  target_0200f084(widget, x, y, duration, mode);
}

extern "C" int main_020458c4_usa_MovePanelObjectAndGuide(
    u8 *panel, u8 *object, short x, short y, unsigned short duration, u8 mode) {
  if (!object)
    return 0;
  if (x != (short)(*(short *)(object + 0x14) + *(short *)(object + 0x38)) ||
      y != target_0200eeec(object)) {
    short guide = object == panel + 0x1a8
                      ? (short)target_0200c4b8(y, -80, 74, -3, 9)
                      : -1;
    if (duration) {
      target_0200f084(object, x, y, duration, mode);
      *(MemberCallbackRecord *)(object + 0xb4) = target_020c210c[5];
      if (guide != -1) {
        moveGuide(panel + 0x560, 0, guide, duration, mode);
        *(MemberCallbackRecord *)(panel + 0x614) = target_020c210c[1];
      }
      return 1;
    }
    target_0200ef44(object, x, y);
    if (guide != -1)
      target_0200ef44(panel + 0x560, 0, guide);
    return 0;
  }
  return 0;
}