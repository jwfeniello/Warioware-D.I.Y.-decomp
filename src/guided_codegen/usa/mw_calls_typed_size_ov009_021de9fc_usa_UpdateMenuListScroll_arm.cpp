#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void target_02005ba4(u8 *, int);
}
extern "C" {
extern u8 target_020c94f4[];
int target_0200c558(int, int, int, int, int);
void target_021e02ec(u8 *), target_021e01c4(u8 *), target_021e0bc0(u8 *);
}
struct MenuView {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void update(int);
};

extern "C" void ov009_021de9fc_usa_UpdateMenuListScroll(u8 *s) {
  if ((*(int *)(s + 0x11270))) {
    --(*(int *)(s + 0x11270));
    (*(int *)(s + 0x11264)) =
        target_0200c558(8 - (*(int *)(s + 0x11270)), 0, 8,
                        (*(int *)(s + 0x1126c)), (*(int *)(s + 0x11268)));
  }
  if ((*(int *)(s + 0x11244)) >= 3) {
    *(int *)(target_020c94f4 + 0x1e0) = -(*(int *)(s + 0x112a4));
    *(short *)(s + 0xe61e) = (*(int *)(s + 0x112a4));
    *(int *)(target_020c94f4 + 0xc0) = (*(int *)(s + 0x11264)) % 152;
    *(short *)(s + 0x3e46) = (-(*(int *)(s + 0x11264))) % 171;
    *(short *)(s + 0xcede) = -(*(int *)(s + 0x11264));
  }
  target_021e02ec(s);
  target_021e01c4(s);
  target_021e0bc0(s);
  int offset = (*(int **)s)[-3];
  ((MenuView *)(s + 56))->update(*(int *)(s + offset + 28));
}
