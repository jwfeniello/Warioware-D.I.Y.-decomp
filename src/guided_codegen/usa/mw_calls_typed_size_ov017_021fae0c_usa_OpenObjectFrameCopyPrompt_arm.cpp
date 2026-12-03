#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
struct Text {
  int header;
  u8 *buffer;
  u8 rest[68];
};
extern "C" {
extern CB target_02205524[], target_020bfc00;
extern u8 target_021cad24[], target_02206ca4[], target_021a0ad0[],
    target_02206dac[], target_021a0b0c[], target_021a2760[];
extern int target_021a2c64, target_021a2ba4;
u8 target_02030fec(u8 *, int);
void target_021fde64(u8 *, int), target_021ff4e0(u8 *, int),
    target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int),
    target_02008e20(u8 *, int), target_0200ea20(u8 *, int),
    target_0200e4a4(u8 *), target_0200c034(Text *),
    target_0200c250(Text *, int, u8 *), target_0200c084(Text *, u8 *),
    target_02038b48(u8 *, u8 *, u8 *, int), target_0200c05c(Text *),
    target_02038290(u8 *, int, CB, CB, CB, CB, CB);
u8 *target_02030f94(u8 *, int), *target_02031018(u8 *, int, int),
    *target_0200c3cc(u8 *, int);
}

extern "C" void ov017_021fae0c_usa_OpenObjectFrameCopyPrompt(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  int size = target_02030fec(*owner, target_021a2c64);
  *(int *)(scene + 0xfbd4) = target_021a2ba4;
  target_021fde64(scene, size);
  target_021ff4e0(scene, size);
  target_0200136c(target_02206ca4);
  target_02009380(target_021a0ad0, target_02206dac, 0, 0);
  target_02008e20(target_021a0b0c, 0);
  target_0200ea20(scene + 0x2678, 0);
  target_0200ea20(scene + 0x35b0, 0);
  target_0200ea20(scene + 0x8a28, 0);
  target_0200e4a4(scene + 0x3160);
  Text text;
  target_0200c034(&text);
  target_0200c250(&text, 2, target_02030f94(*owner, target_021a2ba4));
  target_0200c250(
      &text, 3,
      target_02031018(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0)));
  target_0200c084(&text, target_0200c3cc(target_021a2760, 0x100000));
  target_02038b48(scene, text.buffer, scene + 0x2604, 512);
  CB p53, p27, p102, p104;
  p104 = target_02205524[104];
  p104.encodedThisAdjustment -= 112;
  p102 = target_02205524[102];
  p102.encodedThisAdjustment -= 112;
  p27 = target_02205524[27];
  p27.encodedThisAdjustment -= 112;
  p53 = target_02205524[53];
  p53.encodedThisAdjustment -= 112;
  target_02038290(scene, 0, p53, p27, p102, p104, target_020bfc00);
  target_0200c05c(&text);
}
