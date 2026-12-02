#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ca8;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_021ecd00[];
int target_0203187c(u8 *, u8 *, int);
u8 *target_02030f94(u8 *, int), *target_020315e4(u8 *);
void target_0203b55c(u8 *, u8 *, int), target_021e74ec(u8 *),
    target_02037518(u8 *), target_021e7594(u8 *), target_0200f274(u8 *, int),
    target_0200ee2c(u8 *, int), target_02005ba4(u8 *, int),
    target_0203b330(u8 *);
}

extern "C" void ov012_021e3c60_usa_CommitEditorTextField(u8 *s) {
  u8 name[25];
  target_0203b55c(s + 0x1e854, name, 0);
  if (*(short *)(s + 0x296a) != 0 ||
      !target_0203187c((*(u8 **)(target_021cad24 + 0xb2c)), name,
                       target_021a2ca8 - 1)) {
    switch (*(short *)(s + 0x296a)) {
    case 0:
      target_0203b55c(s + 0x1e854,
                      target_02030f94((*(u8 **)(target_021cad24 + 0xb2c)),
                                      target_021a2ca8 - 1),
                      0);
      break;
    case 2:
      target_0203b55c(s + 0x1e854,
                      target_020315e4((*(u8 **)(target_021cad24 + 0xb2c))), 0);
      target_021e74ec(s);
      break;
    case 3: {
      u8 *data = (*(u8 **)(target_021cad24 + 0xb2c));
      data[0x34] = 0;
      target_0203b55c(s + 0x1e854, data + 0x1c, 0);
      target_02037518(s + 0x920c);
      target_021e7594(s);
      break;
    }
    }
    target_0200f274(s + 0x1e854, 8);
    MemberCallbackRecord cb = target_021ecd00[57];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x1e908) = cb;
    target_0200ee2c(s + 0x295f4, 0);
    target_0200ee2c(s + 0x29764, 0);
    s[0xcb0] &= ~1;
    target_0200ee2c(s + 0xcca4, 0);
    target_02005ba4(s + 0x285c, 8);
  } else {
    target_020388fc(s, s + 0x27f8, target_0200c3cc(target_021a2760, 0xa0014),
                    608, 1, 11, 12, 20);
    target_02038514(s, target_020bfc00, target_020bfc00);
    target_0203b330(s + 0x1e854);
  }
}
