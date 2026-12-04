#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern short target_021e3368[], target_021e3468[];
void target_02011960(u8 *, int, int), target_0200f084(u8 *, int, int, int, int);
}

extern "C" void ov027_021e10dc_usa_ResetSelectionWidgetPositions(u8 *s, u8 *w) {
  *(MemberCallbackRecord *)(w + 180) = target_020bfc00;
  target_02011960(s + 0x2c48, 0, *(int *)(s + 0xd160) * 2);
  target_0200f084(s + 0x2c48, target_021e3368[97], target_021e3368[98], 0, 4);
  target_0200f084(s + 0x2db8, target_021e3468[1], target_021e3468[2], 0, 4);
}