#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c64, target_021a2ba0, target_021a2c68;
extern u8 *target_021cb850;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_02205524[];
void target_0203039c(u8 *, int, int), target_0200f274(u8 *, int),
    target_0200ee2c(u8 *, int), target_0200e460(u8 *),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_02011960(u8 *, int, int), target_02005ba4(u8 *, int),
    target_02038ab8(u8 *, int, u8 *, int), target_02030fd8(u8 *, int, int),
    target_0202ed94(u8 *, int, int);
unsigned target_02031868(unsigned), target_0203135c(u8 *);
}

extern "C" void ov017_021fc2f0_usa_CloseObjectNameEditor(u8 *s) {
  target_0203039c(*(u8 **)(target_021cad24 + 0xb2c), target_021a2c64,
                  target_021a2ba0);
  *(MemberCallbackRecord *)(s + 0xfc34) = target_020bfc00;
  target_0200f274(s + 0xfbd8, 8);
  if (!target_021a2c68) {
    MemberCallbackRecord cb0 = target_02205524[34];
    cb0.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 64652) = cb0;
  } else {
    MemberCallbackRecord cb1 = target_02205524[33];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 64652) = cb1;
    target_0200ee2c(s + 0x1a808, 0);
    target_0200ee2c(s + 0x2a30, 0);
    target_0200e460(s + 0x2a30);
    target_0200ee2c(s + 0x2a30, 1);
  }
  target_0200ee5c(s + 0xc84, 0, target_020bfc00);
  target_0200ee5c(s + 0xa280, 0, target_020bfc00);
}
