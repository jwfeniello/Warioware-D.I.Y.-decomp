#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
u8 target_021e5a34(u8 *, int);
}
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205490;
extern u8 target_021a2760[];
int target_021fffd8(u8 *), target_021fffb4(u8 *), target_0200c3cc(u8 *, int);
void target_021e6ec4(u8 *), target_021fae40(u8 *, int, int, int),
    target_021ff694(u8 *, int, u8 *, int), target_021fc8ec(u8 *, int),
    target_020387d4(u8 *), target_021fc71c(u8 *, int, int),
    target_02012198(u8 *, int, int, int, int),
    target_021fbcd8(u8 *, MemberCallbackRecord, int),
    target_021ea6ac(u8 *, u8 *);
}

struct Panel {
  u8 body[0xcf0];
};
struct Scene {
  u8 pad[0x6e74];
  Panel panels[3];
};

extern "C" void ov005_021ea204_usa_OpenTransferSelectionPanel(u8 *s) {
  (*(int *)(s + 0x25e4)) = 2;
  (*(int *)(s + 0x25ec)) = 2;
  (*(int *)(s + 0x28868)) = 48;
  target_02012198(s + 0x287a0, 1, 16, 1, 0);
  (*(MemberCallbackRecord *)(s + 0x28854)) = target_020bfc00;
  (*(int *)(s + 0x28d14)) = 3;
  (*(int *)(s + 0x28d18)) = 25;
  target_021fbcd8(s, target_02205490, 0);
  (*(int *)(s + 0x25ec)) = 2;
  Panel *p = ((Scene *)s)->panels;
  target_021ea6ac(s, (u8 *)&p[1]);
}
