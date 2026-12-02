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
extern "C" {
void target_021f2d64(u8 *), target_022041c0(u8 *, MemberCallbackRecord);
}

extern "C" void ov019_022036f0_usa_ShowEditorItemList(u8 *s) {
  int item = *(int *)(s + 0x2b768);
  if (item == -1 ||
      !target_02030a34(*(u8 **)(target_021cad24 + 0xb2c), item, 0))
    return;
  target_021f2d64(s);
  target_021f69e8(s, 39, 1, *(int *)(s + 0x2b858), 18);
  target_021f7bf8(s);
  target_021f72fc(s);
  target_02034430(s + 0x5ed08, 0);
  target_0200ea20(s + 62320, 0);
  target_0200ea20(s + 63464, 0);
  target_0200ea20(s + 65064, 0);
  target_0200ea20(s + 69608, 0);
  target_0200ea20(s + 71664, 0);
  MemberCallbackRecord cb = target_0220b5e0[94];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0xec5c) = cb;
  target_022041c0(s, target_020bfc00);
  target_0200ea20(s + 0xec00, 1);
}
