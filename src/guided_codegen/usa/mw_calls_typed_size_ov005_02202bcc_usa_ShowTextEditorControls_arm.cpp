#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
void target_0203b330(u8 *), target_0203b2b8(u8 *, int),
    target_0200ea20(u8 *, int), target_0200e47c(u8 *), target_0200e4a4(u8 *),
    target_0220185c(u8 *, int, int, int), target_0200ee2c(u8 *, int),
    target_021e3bd0(u8 *, int), target_021e3bb0(u8 *, int),
    target_0203b350(u8 *, u8 *);
}

extern "C" void ov005_02202bcc_usa_ShowTextEditorControls(
    u8 *s, u8 *text, MemberCallbackRecord first, MemberCallbackRecord second,
    u8 show, u8 hide) {
  target_0203b330((*(u8 **)(s + 0x22bd8)));
  target_0203b2b8((*(u8 **)(s + 0x22bd8)), 0);
  target_0200ea20((*(u8 **)(s + 0x22bd8)), 1);
  *(MemberCallbackRecord *)((*(u8 **)(s + 0x22bd8)) + 0xb630) = first;
  *(MemberCallbackRecord *)((*(u8 **)(s + 0x22bd8)) + 0xb638) = second;
  if (show) {
    target_0200e47c((*(u8 **)(s + 0x22bd8)) + 0xac30);
    target_0220185c(s, 2, 1, 1);
  }
  if (hide) {
    target_0200e4a4((*(u8 **)(s + 0x22bd8)) + 0xac30);
    target_0220185c(s, 2, 0, 1);
  }
  target_0200e47c((*(u8 **)(s + 0x22bd8)) + 0xada0);
  target_0200ee2c((*(u8 **)(s + 0x22bd8)) + 0xada0, 1);
  target_021e3bd0((*(u8 **)(s + 0x22bd8)), 170);
  target_021e3bb0((*(u8 **)(s + 0x22bd8)), 170);
  target_0203b350((*(u8 **)(s + 0x22bd8)), text);
  target_0200ea20(s + 0x6bec, 1);
}
