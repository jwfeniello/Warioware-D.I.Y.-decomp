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

extern "C" void ov013_021e06a0_usa_ResetPreviewPlayback(u8 *s, u8 *w) {
  if (w)
    target_02037bd4(s, w, 0, 1, 0);
  target_0219f010[0xd3] = 0;
  s[0x18628] = 0;
  target_020346e8(s + 0x1862c, 0);
  target_021e1d4c(s);
  target_021e1e60(s);
  target_0200d814(s + 0x6d34);
  if ((*(u8 **)(target_021cad24 + 0xb2c))[256])
    target_0200aa2c(s + 0x6dd8, 79);
  else
    target_0200aa2c(s + 0x6dd8, 76);
  target_02011960(s + 0x54b8, 0, 0);
  CB cb = target_021e3440[37];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x5524) = cb;
  target_021e1984(s);
}
