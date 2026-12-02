#include "src/guided_codegen/usa/prompt_positions.h"
typedef unsigned long long U64;
extern "C" {
extern u8 *target_021a2b90;
extern int target_021a2bc8, target_021a2b84;
extern MemberCallbackRecord target_02204fa0[], target_02205048;
u8 *target_020263b8();
U64 target_02026614(u8 *, int);
int target_020266b4(u8 *, U64, int), target_02026674(u8 *, U64, int, int, int),
    target_020ab570(u8 *, u8 *);
void target_0203b55c(u8 *, signed char *, int),
    target_020956d8(u8 *, u8 *, int), target_021f8634(u8 *),
    target_021fcb2c(u8 *, int, u8 *, u8 *), target_021f8c80(u8 *, int),
    target_02201a5c(u8 *, u8 *, int, int), target_021f8598(u8 *, int),
    target_021fbd50(u8 *, int, MemberCallbackRecord, int);
}

extern "C" void ov005_021f90c4_usa_CommitFriendCode(u8 *s) {
  int unchanged = 0;
  int i;
  u8 *data;
  int error;
  int index;
  u8 *save = target_020263b8();
  signed char *digits = (signed char *)target_0200c3cc(target_021a2760, 31);
  *(U64 *)(target_021a2b90 + 0x744) = 0;
  signed char text[37];
  target_0203b55c(*(u8 **)(s + 0x22bd8), text, 1);
  data = target_021a2b90;
  U64 place = 100000000000ULL;
  for (i = 0; i < 12; ++i) {
    if (!text[3 * i])
      break;
    for (int j = 0; j < 10; ++j) {
      if (text[3 * i + 2] == digits[3 * j + 2]) {
        *(U64 *)(data + 0x744) += place * j;
        break;
      }
    }
    place /= 10;
  }
  index = target_021a2b84 + 5 * target_021a2bc8;
  int status;
  error = -1;
  if ((data + index)[0x69a]) {
    U64 code = *(U64 *)(data + 0x744);
    if (code == target_02026614(save, index)) {
      status = 0;
      data = target_021a2b90;
      if (!target_020ab570(data + 0x730, data + 0x2e4 + index * 19))
        unchanged = 1;
    } else
      status = target_020266b4(save, code, index);
  } else
    status = target_02026674(save, *(U64 *)(data + 0x744), 0, index, 0);
  switch (status) {
  case 0:
    if (!unchanged) {
      data = target_021a2b90;
      target_020956d8(data + 0x730, data + 0x2e4 + index * 19, 19);
      target_021f8634(s);
    }
    break;
  case 1:
  case 3:
    error = 0x70076;
    break;
  case 2:
    error = 0x70076;
    break;
  case 4:
    error = 0x70070;
    break;
  case 5:
    error = 0x70079;
    break;
  }
  if (error >= 0) {
    target_021fcb2c(s, target_0200c3cc(target_021a2760, error), s + 0x28610,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[127];
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, cb, target_020bfc00);
  } else {
    target_021f8c80(s, 0);
    target_02201a5c(s, (u8 *)((unsigned)(s + 0x4adc) + 0x2e0), 1, 0);
    target_021f8598(s, 0);
    target_021fbd50(s, 0, target_02205048, 0);
  }
}
