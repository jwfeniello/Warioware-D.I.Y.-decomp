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

extern "C" void ov017_021fc4b4_usa_SelectObjectEditorOption(u8 *s, u8 *button) {
  if (s[0xfbc0] == button[0xbc])
    return;
  s[0xfbc0] = button[0xbc];
  *(int *)(s + 0xfbcc) = target_02031868(s[0xfbc0]);
  target_02011960(s + 0x85d8, 0, button[0xbc]);
  short y = *(short *)(button + 0x16);
  short x = *(short *)(button + 0x14);
  *(short *)(s + 0x85ec) = x;
  *(short *)(s + 0x85ee) = y;
  target_02011960(s + 0xf108, 0, s[0xfbc0]);
  int value = button[0xbc];
  unsigned capacity = target_0203135c(*(u8 **)(target_021cad24 + 0xb2c));
  int available = capacity >= target_02031868(value);
  target_02011960(s + 0x8748, 0, available ? 0 : 2);
  target_02005ba4(s + 0x2668, 5);
}
