#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
extern "C" {
extern u8 target_0219f010[], target_021cad24[], target_020ca010[];
extern int target_021a2c24;
extern CB target_021e3440[];
void target_020346e8(u8 *, int), target_021e1d4c(u8 *), target_021e1e60(u8 *),
    target_0200d814(u8 *), target_0200aa2c(u8 *, short),
    target_02011960(u8 *, int, int), target_021e1984(u8 *),
    target_0200f274(u8 *, int), target_02005f8c(u8 *, int),
    target_02012198(u8 *, int, int, int, int);
}

extern "C" void ov013_021e08d8_usa_ActivatePreviewPageButton(u8 *s, u8 *w) {
  if (*(short *)(s + 0x265e) == 1) {
    target_02037bd4(s, w, 0, 1, 0);
    target_0200f274(s + 56, 8);
    CB cb = target_021e3440[34];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(s + 236) = cb;
    s[88] |= 128;
    return;
  }
  target_02005f8c(target_020ca010, 16);
  if (s[0x18628]) {
    s[0x18628] = 0;
    target_0219f010[0xd3] = 0;
    target_021e1984(s);
  }
  if (target_021a2c24 == 1)
    target_02037bd4(s, w, 0, 3, 0);
  else
    target_02037bd4(s, w, 0, 1, 0);
  target_02012198(s + 0xc690, 2, 16, 8, 1);
  CB cb = target_021e3440[14];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0xc744) = cb;
}
