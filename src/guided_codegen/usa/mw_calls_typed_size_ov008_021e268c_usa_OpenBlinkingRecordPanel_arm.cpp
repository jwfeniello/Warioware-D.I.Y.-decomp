#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Panel {
  int state[5];
};
extern "C" {
extern u8 target_021e63a4[], target_021a0b20[], target_021e6538[],
    target_021e654c[], target_021e6560[];
extern MemberCallbackRecord target_021e5540[], target_020bfc00;
void target_0200136c(u8 *), target_02008c18(Panel *), target_02008c44(Panel *),
    target_02009380(Panel *, u8 *, int, int),
    target_02008fe0(u8 *, int, int, Panel *), target_0200f274(u8 *, int),
    target_021e2464(u8 *);
}

extern "C" void ov008_021e268c_usa_OpenBlinkingRecordPanel(u8 *s) {
  target_0200136c(target_021e63a4);
  Panel panel;
  target_02008c18(&panel);
  target_02009380(&panel, target_021e6538, 0, 0);
  target_02008fe0(target_021a0b20, 4, 4, &panel);
  target_0200f274(s + 0x2593c, 30);
  MemberCallbackRecord cb = target_021e5540[11];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x259f0) = cb;
  target_02008c44(&panel);
}
