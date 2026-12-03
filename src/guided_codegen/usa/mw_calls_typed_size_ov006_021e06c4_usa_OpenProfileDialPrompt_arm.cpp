#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void target_02012198(u8 *, int, int, int, int), target_020060b8(u8 *, int),
    target_020183dc(u8 *), target_02017b9c(u8 *);
}
extern "C" {
void target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     int, int, int, int, int, int),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord), target_0200d814(u8 *),
    target_0200d75c(u8 *, int, int, int, int, int);
}

extern "C" void ov006_021e06c4_usa_OpenProfileDialPrompt(u8 *s) {
  int msg = target_0200c3cc(target_021a2760, 0x18000d);
  target_02038880(s, 7, 3, 18, 18, 10, 5, 12, 6, s + 0x2514, msg, 768, 0, 1, 2,
                  11, 12);
  MemberCallbackRecord cb = target_021e17a0[11];
  cb.encodedThisAdjustment -= 112;
  target_020386ec(s, s + 0x40f8, cb);
  target_0200d814(s + 0x4364);
  *(short *)(s + 0x4378) = 0;
  *(short *)(s + 0x437a) = 0;
  target_02037bd4(s, s + 0x44b0, 0, 0, 0);
  *(short *)(s + 0x44c4) = 128;
  s[0x458e] = 0;
  u8 *track = s + 0x44d4;
  if (track) {
    target_0200d814(track);
    target_0200d75c(track, 0, -1, 0, 0, 1);
    target_0200d75c(track, 30, -1, 25, 0, 1);
    target_0200d75c(track, 90, -1, -25, 0, 1);
    target_0200d75c(track, 120, -1, 0, 0, 1);
    track[8] |= 2;
  }
  s[0x41f0] &= ~128;
}
