#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Store {
  u8 pad[0xf64];
  u8 list[0xb10];
};
extern "C" {
extern Store *target_021a2b90;
extern CB target_02204fa0[];
void target_02201a5c(u8 *, void *, int, int), target_0200aa2c(void *, short),
    target_021f5544(u8 *, int, CB), target_0200ea20(void *, int),
    target_022025a8(u8 *, int), target_022026f8(u8 *, void *, int),
    target_021f5a68(u8 *, int);
}
extern "C" {
void target_02038600(u8 *, CB, CB),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, void *, int,
                    int, int, int, int, int, int);
}

extern "C" void ov005_021f39b4_usa_OpenTransferRecordConfirmation(u8 *s,
                                                                  void *w) {
  CB yes, no;
  target_02201a5c(s, w, 1, 1);
  target_02038880(s, 1, 7, 30, 16, 0, 0, 0, 0, s + 0x28b4c, 0, 256, 4, 0, 2, 11,
                  12);
  no = target_02204fa0[438];
  no.encodedThisAdjustment -= 112;
  yes = target_02204fa0[435];
  yes.encodedThisAdjustment -= 112;
  target_02038600(s, yes, no);
  CB cb = target_02204fa0[440];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x180) = cb;
  target_0200ea20(s + 0x1870c, 0);
  target_021f5a68(s, 0);
}
