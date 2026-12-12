/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateRecordSlotSelection ov008_021e0744_usa_ActivateRecordSlotSelection
#define RestartControlAnimation target_0200f274
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define PlaySoundEffectAlt target_02005bb0
#define MoveControlToControl target_0200ef78
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define MemCopy32 target_020955c4
#define SetRecordSlotHalfword target_0202a3dc
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define GetSaveRecordSize target_0202d410
#define GetRecordSlotHalfword target_0202a3f0
#define gBgLayers target_021a0ad0
#define gScreens target_020c94f4
#define LoadSaveRecordToBuffer target_0202be60
#define LoadRecordSlotArchives target_021e3578
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define IsStorageFlag2Clear target_02039df4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec, target_021a2bf0;
extern u8 gSaveManager[], gSaveManagerHigh[];
extern MemberCallbackRecord target_021e5540[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    MemCopy32(u8 *, u8 *, unsigned), SetRecordSlotHalfword(u8 *, int, int, int),
    SetAnimationActive(u8 *, int), RestartControlAnimation(u8 *, int),
    PlaySoundEffect(u8 *, int);
unsigned GetSaveRecordSize(int);
short GetRecordSlotHalfword(u8 *, int, int);
}
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 target_021e63a4[], gBgLayers[], target_021a0b20[],
    gScreens[], *target_021e5700[], *target_021e56dc[];
extern MemberCallbackRecord gNoCallback;
void LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int), LoadRecordSlotArchives(u8 *),
    LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    SetControlVisibility(u8 *, int), ShowControlWithParams(u8 *, int, int, int, int),
    PlaySoundIfEnabled(u8 *, int), PlaySoundEffectAlt(u8 *, int),
    MoveControlToControl(u8 *, u8 *), UpdateAnimationTimer(u8 *),
    SetWidgetPosition(u8 *, int, int), PushControlAnimationKeyframe(u8 *, int),
    SetSpriteAnimationIndex(u8 *, short);
int IsStorageFlag2Clear();
}

extern "C" void ActivateRecordSlotSelection(u8 *s) {
  ShowControlWithParams(s + 0x2fa44, 2, 16, 1, 1);
  PlaySoundEffectAlt(s + 0x22654, 100);
  RestartControlAnimation(s + 56, 24);
  {
    MemberCallbackRecord cb = target_021e5540[24];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 236) = cb;
  }
  *(MemberCallbackRecord *)(s + 148) = gNoCallback;
  target_021a2bec = 0;
  MoveControlToControl(s + 0x24e54, s + 0x24b74);
  for (int i = 0; i < 2; i++) {
    u8 *w = ((Widget *)(s + 0x24b74))[i + 3].data;
    UpdateAnimationTimer(w + 36);
    SetWidgetPosition(w, 0, 0);
  }
  PushControlAnimationKeyframe(((Widget *)(s + 0x24b74))[target_021a2bec + 3].data + 36, 3);
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  SetSpriteAnimationIndex(s + 0x24714, target_021a2bf0 + 81);
}
