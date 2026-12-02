#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[];
void target_0203b55c(u8 *, u8 *, int), target_0200f274(u8 *, int),
    target_0203b330(u8 *);
int target_020318e8(u8 *, u8 *, int, int);
u8 *target_02031018(u8 *, int, int);
}

extern "C" {
extern int target_021a2ba4;
void target_0200ee2c(u8 *, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021fdc98(u8 *),
    target_021fefa4(u8 *, int);
int target_0203187c(u8 *, u8 *, int);
u8 *target_02030f94(u8 *, int);
}

extern "C" void ov017_021fb9a4_usa_CommitSelectedObjectName(u8 *s) {
  u8 name[19];
  target_0203b55c(s + 0xfbd8, name, 0);
  u8 **game = &target_021cb850;
  if (!target_020318e8((*game), name, target_021a2ba4, *(int *)(s + 0xfbd0))) {
    target_0203b55c(
        s + 0xfbd8,
        target_02031018((*game), target_021a2ba4, *(int *)(s + 0xfbd0)), 0);
    target_0200f274(s + 0xfbd8, 8);
    MemberCallbackRecord cb = target_02205524[43];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xfc8c) = cb;
    target_0200ee2c(s + 0x1a978, 0);
    target_0200ee5c(s + 0x9ec8, 0, target_020bfc00);
    target_0200ee5c(s + 0xc84, 0, target_020bfc00);
    target_02005ba4(s + 0x2668, 8);
  } else {
    target_020388fc(s, s + 0x2618, target_0200c3cc(target_021a2760, 0x100008),
                    512, 1, 11, 12, 20);
    target_02038514(s, target_020bfc00, target_020bfc00);
    target_0203b330(s + 0xfbd8);
  }
}
