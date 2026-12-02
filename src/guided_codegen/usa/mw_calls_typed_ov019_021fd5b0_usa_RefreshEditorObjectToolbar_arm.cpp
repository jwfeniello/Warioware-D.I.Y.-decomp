#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_02034460(u8 *, int), target_021f908c(u8 *), target_020168f8(u8 *),
    target_021f7950(u8 *, int);
}
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void target_022043bc(u8 *), target_021fcaf0(u8 *), target_02203568(u8 *),
    target_0200f084(u8 *, int, int, int, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_02204278(u8 *, MemberCallbackRecord), target_0200e4a4(u8 *),
    target_0200ee2c(u8 *, int), target_02011960(u8 *, int, int),
    target_021f77f8(u8 *, int), target_021f8960(u8 *), target_021f89e4(u8 *),
    target_021f8a94(u8 *, int, int, int, int, int, int),
    target_021f168c(u8 *, int);
int target_02203634(u8 *), target_02206b60(u8 *),
    target_02030a34(u8 *, int, int), target_020313b4(u8 *),
    target_02206430(u8 *, int), target_02206510(u8 *, int, int, int),
    target_022063dc(u8 *), target_02030d0c(u8 *, int);
}

extern "C" void ov019_021fd5b0_usa_RefreshEditorObjectToolbar(u8 *s, int reset,
                                                              int refresh,
                                                              int mode) {
  s[0x58] &= ~128;
  target_022043bc(s);
  int selected = (*(int *)(s + 178196)) != -1;
  int empty = 0;
  if (selected && !target_02030a34((*(u8 **)(target_021cad24 + 0xb2c)),
                                   (*(int *)(s + 178196)), 0))
    empty = 1;
  if (reset)
    target_021fcaf0(s);
  target_0200ea20(s + 0x5028, 1);
  target_0200ea20(s + 0x5198, 1);
  target_0200ea20(s + 0x7bc8, (*(int *)(s + 177988)) == 0);
  target_0200ea20(s + 0xa9f8, (*(int *)(s + 177988)) == 1);
  target_0200ea20(s + 0xaad0, 1);
  if (selected) {
    if (refresh)
      target_02203568(s);
  } else {
    target_0200f084(s + 0xd8d0, 256, target_02203634(s), 8, 4);
    target_0200ee5c(s + 0xd8d0, 0, target_020bfc00);
  }
  if (refresh) {
    target_02204278(s, cursorCallback(64));
    target_0200e4a4(s + 0xec00);
  }
  if (!selected)
    target_02204278(s, target_020bfc00);
  target_0200ee2c(s + 0x2ac8, !selected);
  target_0200ee2c(s + 0x2c38, !selected);
  target_02011960(s + 0x2c38, target_02206b60(s), 0);
  target_0200e4a4(s + 0x2da8);
  target_0200ee2c(s + 0x2f18, selected && !empty);
  target_0200ee2c(
      s + 0x3088,
      !selected && target_020313b4((*(u8 **)(target_021cad24 + 0xb2c))) >= 1);
  target_0200ee2c(
      s + 0x31f8,
      !selected && target_020313b4((*(u8 **)(target_021cad24 + 0xb2c))) >= 2);
  target_0200ee2c(s + 0x3368, selected && !empty &&
                                  !target_02206430(s, (*(int *)(s + 178196))));
  target_0200ee2c(s + 0x34d8, selected && !empty &&
                                  target_02206430(s, (*(int *)(s + 178196))));
  target_0200ee2c(s + 0x37b8, 0);
  target_0200ee2c(s + 0x3a98, 0);
  target_0200ee2c(s + 0x3c08, 0);
  target_0200ee2c(s + 0x3d78, selected);
  target_0200ee2c(s + 0x4058, 0);
  target_0200ee2c(s + 0x41c8, 0);
  target_0200ee2c(s + 0x4338, 0);
  target_0200ee2c(s + 0x44a8, 0);
  target_0200ee2c(s + 0x4788, 0);
  target_0200ee2c(s + 0x48f8, 0);
  target_0200ee2c(s + 0x4a68, 0);
  target_0200ee2c(s + 0x4bd8, !selected);
  target_0200ee2c(s + 0x4d48, !selected);
  target_0200ee2c(s + 0x4eb8, !selected);
  if (target_021a2c24 == 4 && selected) {
    target_0200ee2c(s + 0x3648,
                    selected && empty &&
                        !target_02206510(s, (*(int *)(s + 178196)), 0, 6));
    target_0200ee2c(s + 0x4618,
                    selected && !empty &&
                        !target_02206510(s, (*(int *)(s + 178196)), 0, 6));
  } else {
    target_0200ee2c(s + 0x3648, selected && empty && !target_022063dc(s));
    target_0200ee2c(s + 0x4618, selected && !empty && !target_022063dc(s));
  }
  target_0200e4a4(s + 0x5308);
  target_0200e4a4(s + 0x5478);
  target_0200ee2c(s + 0x55e8, !selected);
  target_0200ee2c(s + 0x63b0, !selected);
  if (selected && !empty)
    target_02011960(s + 0x4618, 0,
                    target_02030d0c((*(u8 **)(target_021cad24 + 0xb2c)),
                                    (*(int *)(s + 178196)))
                        ? 2
                        : 0);
  if (selected)
    target_0200e4a4(s + 0x37b8);
  target_020168f8(s + 0x2b978);
  target_021f77f8(s, !selected);
  target_021f8960(s);
  target_021f89e4(s);
  target_021f8a94(s, mode, 0, 1, 1, 1, 0);
  target_021f168c(s, (*(int *)(s + 177968)) == 0);
  target_0200ea20(s + 0x11c80, 0);
}
