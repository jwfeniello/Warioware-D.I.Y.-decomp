#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 low : 2, selected : 1, enabled : 1, other : 4;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
void target_0200ee2c(u8 *, int), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int), target_021e1cac(u8 *, u8 *),
    target_020463c0(u8 *, int, int, int);
int target_021e7700(u8 *);
}
extern "C" {
extern u8 target_020c975c[];
void target_021e1b58(u8 *, u8 *);
}

extern "C" void ov002_021e1c28_usa_UpdateMenuCursorSelection(u8 *scene,
                                                             u8 *widget) {
  if (!((Flags *)(widget + 32))->enabled)
    return;
  Flags *f = (Flags *)(scene + 0x24b4);
  target_0200ea20(scene + 0x17a70, (f->enabled || f->selected) ? 1 : 0);
  if ((target_020c975c[120] ? *(int *)(target_020c975c + 4) : 0) & 1)
    target_021e1b58(scene, widget);
}
