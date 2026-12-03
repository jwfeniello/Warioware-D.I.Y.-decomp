#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void target_02012198(u8 *, int, int, int, int), target_020060b8(u8 *, int),
    target_020183dc(u8 *), target_02017b9c(u8 *);
}
extern "C" {
extern u8 target_021a2d24[], target_021cad24[];
extern int target_021a5850;
void target_0202c25c(u8 *), target_021e0b70(u8 *, u8 *),
    target_02011960(u8 *, int, int), target_02043ae4(u8 *, int),
    target_0200ea20(u8 *, int), target_0200f144(u8 *, u8 *, int, int);
}
struct Widget {
  u8 before[32];
  u8 low : 7, disabled : 1;
  u8 rest[335];
};

extern "C" void ov006_021e0e64_usa_SelectProfileMenuItem(u8 *s, int index) {
  for (int i = 0; i < 6; i++) {
    u8 *w = s + 0x2600 + i * 368;
    ((Widget *)w)->disabled = 0;
    target_02011960(w, 0, 0);
  }
  (*(int *)(s + 0x11be4)) = index;
  if (index >= 0 && index < 6) {
    target_02043ae4(s + 0x23e8,
                    target_0200c3cc(target_021a2760, 0x180001 + index));
    target_0200ea20(s + 0x2ea0, 1);
    target_0200f144(s + 0x2ea0, s + 0x2600 + (*(int *)(s + 0x11be4)) * 368, 8,
                    4);
    target_02037bd4(s, s + 0x2ea0, 0, (*(int *)(s + 0x11be4)), 0);
    ((Widget *)(s + 0x2600))[(*(int *)(s + 0x11be4))].disabled = 1;
    target_02011960(s + 0x2600 + (*(int *)(s + 0x11be4)) * 368, 0, 1);
  } else
    target_0200ea20(s + 0x2ea0, 0);
}
