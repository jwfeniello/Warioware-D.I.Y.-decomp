#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e2180[];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02011960(u8 *, int, int), target_020346e8(u8 *, int),
    target_021e1030(u8 *, int), target_021e1204(u8 *), target_021e0fd8(u8 *);
}

template <class T, class P> inline T &sceneField(const P &base, int offset) {
  return *(T *)((unsigned char *)base + offset);
}

extern "C" void ov027_021e0598_usa_RestartSelectedSoundItem(u8 *s, u8 *button) {
  target_02037bd4(s, button, 0, 1, 0);
  target_02011960(s + 0x27f8, 2, 0);
  MemberCallbackRecord action = target_021e2180[24];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x2864) = action;
  int index = *(int *)(s + 0xd160);
  if (!index || s[0xd15c] || index * 32 - 1 != sceneField<int>(s, 0xd1b0))
    target_020346e8(s + 0xd1a4, index * 32);
  else {
    target_020346e8(s + 0xd1a4, 0);
    *(int *)(s + 0xd160) = 0;
    *(int *)(s + 0xd164) = *(int *)(s + 0xd160) + 1;
    target_021e1030(s, *(int *)(s + 0xd160));
    target_021e1204(s);
  }
  s[0xd15c] = 0;
  target_021e0fd8(s);
}