#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c34;
extern u8 *target_021cb850, target_021a2d4c[], target_021a2d5f[],
    target_021b5d24[], target_021b5d40[];
extern MemberCallbackRecord target_021e5540[];
int target_0203cd60(u8 *);
void target_0203b55c(u8 *, u8 *, int), target_0203b330(u8 *),
    target_0200f274(u8 *, int), target_0200ee2c(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_020956d8(u8 *, u8 *, int);
}

extern "C" void ov008_021e1d04_usa_CommitTextEditorMode(u8 *s) {
  if (target_0203cd60(s + 0x2fb50)) {
    target_020388fc(s, s + 0x2262c, target_0200c3cc(target_021a2760, 0x30008),
                    640, 1, 11, 12, 20);
    target_02038514(s, target_020bfc00, target_020bfc00);
    target_0203b330(s + 0x2fb50);
  } else {
    switch (target_021a2c34) {
    case 0: {
      target_021b5d24[0x34] = 0;
      target_0203b55c(s + 0x2fb50, target_021b5d40, 0);
      target_0200f274(s + 0x2fb50, 8);
      MemberCallbackRecord cb = target_021e5540[17];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 195588) = cb;
      target_0200ee2c(s + 0x3a8f0, 0);
      target_0200ee2c(s + 0x3aa60, 0);
      s[0xcb0] &= ~1;
      target_0200ee2c(s + 0x2395c, 1);
      target_0200ee2c(s + 0x23acc, 1);
      break;
    }
    case 1: {
      target_021b5d24[0x34] = 0;
      target_0203b55c(s + 0x2fb50, target_021b5d40, 0);
      target_02012198(s + 0x2fa44, 2, 16, 1, 1);
      MemberCallbackRecord cb = target_021e5540[27];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 195320) = cb;
      break;
    }
    case 2: {
      target_021b5d24[0x34] = 0;
      target_0203b55c(s + 0x2fb50, target_021b5d40, 0);
      target_02012198(s + 0x2fa44, 2, 16, 1, 1);
      MemberCallbackRecord cb = target_021e5540[5];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 195320) = cb;
      break;
    }
    }
    u8 **const game = &target_021cb850;
    u8 *data = *game;
    data[0x47] = 0;
    target_020956d8(target_021a2d4c, data + 0x35, 19);
    data = *game;
    data[0x5a] = 0;
    target_020956d8(target_021a2d5f, data + 0x48, 19);
  }
}
