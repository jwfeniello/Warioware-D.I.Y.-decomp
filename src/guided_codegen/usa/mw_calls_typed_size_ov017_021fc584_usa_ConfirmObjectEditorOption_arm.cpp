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

extern "C" void ov017_021fc584_usa_ConfirmObjectEditorOption(u8 *scene,
                                                             u8 *control) {
  u8 *s = scene;
  u8 *button = control;
  int selected;
  u8 **game = &target_021cb850;
  unsigned capacity;
  selected = s[0xfbc0];
  capacity = target_0203135c(*game);
  int available = capacity >= target_02031868(selected);
  if (!available) {
    target_02005ba4(s + 0x2668, 3);
    target_02038ab8(s, 0x100003, s + 0x2618, 512);
    MemberCallbackRecord cb0 = target_02205524[31];
    cb0.encodedThisAdjustment -= 112;
    target_02038514(s, target_020bfc00, cb0);
  } else {
    target_02037bd4(s, button, 0, 1, 0);
    target_02030fd8(*game, target_021a2c64, s[0xfbc0]);
    target_0202ed94(*game, target_021a2c64, 0);
    *(int *)(s + 0x44) = 0;
    MemberCallbackRecord cb1 = target_02205524[65];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 148) = cb1;
    s[0x58] |= 128;
  }
}
