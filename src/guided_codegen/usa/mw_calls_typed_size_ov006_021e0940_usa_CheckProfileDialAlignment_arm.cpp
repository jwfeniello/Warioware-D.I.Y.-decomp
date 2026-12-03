#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void target_02012198(u8 *, int, int, int, int), target_020060b8(u8 *, int),
    target_020183dc(u8 *), target_02017b9c(u8 *);
}
extern "C" {
void target_0200ee98(u8 *), target_0200f274(u8 *, unsigned short),
    target_02005ba4(u8 *, int);
u8 *target_02088374(u8 *, unsigned short);
}

extern "C" void ov006_021e0940_usa_CheckProfileDialAlignment(u8 *s) {
  target_0200ee98(s + 0x44b0);
  int diff = *(short *)(s + 0x4354) - *(short *)(s + 0x44c4);
  int mode;
  if (diff > -8 && diff < 8)
    mode = 3;
  else if (diff > 0)
    mode = 2;
  else
    mode = 1;
  target_02037bd4(s, s + 0x44b0, mode, 0, 0);
  if (mode == 3) {
    u8 *data = *(u8 **)(s + 0x44b4);
    if (data) {
      u8 *anim = target_02088374(*(u8 **)(s + 0x24d4),
                                 *(unsigned short *)(data + 8 + mode * 2));
      int frames = 0;
      unsigned i;
      unsigned nframes;
      nframes = *(unsigned short *)anim;
      for (i = 0; i < nframes; i++)
        frames += *(unsigned short *)(*(u8 **)(anim + 12) + i * 8 + 4);
      target_0200f274(s + 0x40f8, frames + 30);
    }
    *(short *)(s + 0x44c4) += (short)diff;
    s[0x11be1] = 1;
    target_02005ba4(s + 0x120, 329);
  } else {
    s[0x458e] = 1;
    target_0200f274(s + 0x40f8, 60);
    s[0x11be1] = 0;
    target_02005ba4(s + 0x120, 330);
  }
  MemberCallbackRecord cb = target_021e17a0[15];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x41ac) = cb;
}
