/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartSelectedSoundItem ov027_021e0598_usa_RestartSelectedSoundItem
#define InitTempoTiming target_020346e8
#define ActivateButtonAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define UpdateSoundItemEntryAnimation target_021e1030
#define RefreshSelectedItemHighlight target_021e1204
#define HideBgLayers_021e0fd8 target_021e0fd8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e2180[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetEntryAnimation(u8 *, int, int), InitTempoTiming(u8 *, int),
    UpdateSoundItemEntryAnimation(u8 *, int), RefreshSelectedItemHighlight(u8 *), HideBgLayers_021e0fd8(u8 *);
}

template <class T, class P> inline T &sceneField(const P &base, int offset) {
  return *(T *)((unsigned char *)base + offset);
}

extern "C" void RestartSelectedSoundItem(u8 *s, u8 *button) {
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  SetEntryAnimation(s + 0x27f8, 2, 0);
  MemberCallbackRecord action = target_021e2180[24];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x2864) = action;
  int index = *(int *)(s + 0xd160);
  if (!index || s[0xd15c] || index * 32 - 1 != sceneField<int>(s, 0xd1b0))
    InitTempoTiming(s + 0xd1a4, index * 32);
  else {
    InitTempoTiming(s + 0xd1a4, 0);
    *(int *)(s + 0xd160) = 0;
    *(int *)(s + 0xd164) = *(int *)(s + 0xd160) + 1;
    UpdateSoundItemEntryAnimation(s, *(int *)(s + 0xd160));
    RefreshSelectedItemHighlight(s);
  }
  s[0xd15c] = 0;
  HideBgLayers_021e0fd8(s);
}