typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int target_0202d690(u8 *, int, int), target_021e389c(int, int, int),
    target_0202d6f8(u8 *, int, int), target_0200eed4(u8 *),
    target_02030a34(u8 *, int, int), target_02039dbc();
void target_022043bc(u8 *), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_02203498(u8 *, u8 *, int, int),
    target_02203568(u8 *), target_0200ee2c(u8 *, int), target_0200e360(u8 *),
    target_021f168c(u8 *, int), target_02005b84(u8 *, int),
    target_021f6a54(u8 *), target_021f72fc(u8 *), target_021f7370(u8 *),
    target_021f7d38(u8 *), target_021fab54(u8 *), target_021f8e24(u8 *);
}
struct Flags {
  unsigned char low : 7, active : 1;
};
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
void target_022032e4(u8 *, u8 *, int, int), target_021fb614(u8 *),
    target_02203818(u8 *), target_02038ca0(u8 *, u8 *, int),
    target_021fc9c0(u8 *), target_021f80b0(u8 *);
int target_0200c3cc(u8 *, int), target_02206510(u8 *, int, int, int);
}
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[], target_020bfc00;
void target_021f1b0c(u8 *, int, int, int), target_021e93b8(int *, int, int),
    target_021f69e8(u8 *, int, int, int, int), target_021f7bf8(u8 *),
    target_02034430(u8 *, int), target_02204164(u8 *, MemberCallbackRecord);
int target_0202dde8(u8 *);
}

extern "C" void ov019_02203818_usa_PositionEditorList(u8 *s) {
  target_021f7370(s);
  if (*(int *)(s + 0x2b730) == 1 &&
      !target_02030a34(*(u8 **)(target_021cad24 + 0xb2c), *(int *)(s + 0x2b768),
                       *(int *)(s + 0x2b76c)))
    return;
  target_021f1b0c(s, *(int *)(s + 0x2b730) == 1 ? 11 : 18, 21, 0);
  int row = 0;
  if (*(int *)(s + 0x2b730) != 1) {
    if (s[0x2b7f3])
      row = *(int *)(s + 0x2b7e8) * 3 - 9;
    else if (!target_0202dde8(s + 0x2b770))
      row = *(int *)(s + 0x2b7ec) * 3 - 9;
    else
      row = (*(int *)(s + 0x2b7ec) + target_0202dde8(s + 0x2b770)) * 3 - 4;
    target_021e93b8(&row, 0, *(int *)(s + 0x2b860) - 18);
  }
  *(short *)(s + 0x1182a) = -row * 8;
  *(short *)(s + 0x11a72) = -row * 8;
  target_021f69e8(s, 39, 1, row, 18);
  target_021f7bf8(s);
  target_02034430(s + 0x5ed08, 0);
  target_0200ea20(s + 62320, 0);
  target_0200ea20(s + 63464, 0);
  target_0200ea20(s + 65064, 0);
  target_0200ea20(s + 69608, 0);
  target_0200ea20(s + 71664, 1);
  MemberCallbackRecord cb = target_0220b5e0[92];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0xec5c) = cb;
  target_02204164(s, target_020bfc00);
  *(int *)(s + 0x119bc) = 1;
  *(int *)(s + 0x11c04) = 1;
}
